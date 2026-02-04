#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "ws.h"
#include "sha1.h"

#define WS_BUF_SIZE 4096

static const char BASE64[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static void base64_encode(const unsigned char *in, const unsigned long in_len, char *out) {
  unsigned long in_index = 0;
  unsigned long out_index = 0;

  while (in_index < in_len) {
    // process group of 24 bit

    // first 6-bit
    out[out_index++] = BASE64[ (in[in_index] & 0xFC) >> 2 ];

    if ((in_index + 1) == in_len) {
      // padding case n.1
      //
      // Remaining bits to process are the right-most 2 bit of on the
      // last byte of input. we also need to add two bytes of padding
      out[out_index++] = BASE64[ ((in[in_index] & 0x3) << 4) ];
      out[out_index++] = '=';
      out[out_index++] = '=';
      break;
    }

    // second 6-bit
    out[out_index++] = BASE64[ ((in[in_index] & 0x3) << 4) | ((in[in_index+1] & 0xF0) >> 4) ];

    if ((in_index + 2) == in_len) {
      // padding case n.2
      //
      // Remaining bits to process are the right most 4 bit on the
      // last byte of input. We also need to add a single byte of
      // padding.
      out[out_index++] = BASE64[ ((in[in_index + 1] & 0xF) << 2) ];
      out[out_index++] = '=';
      break;
    }

    // third 6-bit
    out[out_index++] = BASE64[ ((in[in_index + 1] & 0xF) << 2) | ((in[in_index + 2] & 0xC0) >> 6) ];

    // fourth 6-bit
    out[out_index++] = BASE64[ in[in_index + 2] & 0x3F ];

    in_index += 3;
  }

  out[out_index] = '\0';
  return;
}

// Compute WebSocket accept key
static char *compute_ws_accept_key(const char *client_key) {
    const char *magic = "258EAFA5-E914-47DA-95CA-C5AB0DC85B11";
    char buffer[512];
    unsigned char sha1_result[20];

    snprintf(buffer, sizeof(buffer), "%s%s", client_key, magic);

    SHA1_CTX ctx;
    SHA1_Init(&ctx);
    SHA1_Update(&ctx, (unsigned char*)buffer, strlen(buffer));
    SHA1_Final(sha1_result, &ctx);

    // base64 encode result
    static char b64_out[64];
    base64_encode(sha1_result, 20, b64_out);

    return b64_out;
}

// Read HTTP headers until double CRLF found, store in buffer
static int read_http_headers(int client_fd, char *buffer, size_t size) {
    size_t total = 0;
    while (total < size - 1) {
        ssize_t r = read(client_fd, buffer + total, 1);
        if (r <= 0) return -1;
        total += r;
        if (total >= 4 && 
            strncmp(buffer + total - 4, "\r\n\r\n", 4) == 0) {
            buffer[total] = 0;
            return total;
        }
    }
    return -1;
}

// Extract Sec-WebSocket-Key header value
static int extract_sec_ws_key(const char *headers, char *key, size_t key_size) {
    const char *p = strstr(headers, "Sec-WebSocket-Key: ");
    if (!p) return -1;
    p += strlen("Sec-WebSocket-Key: ");
    size_t i = 0;
    while (p[i] != '\r' && p[i] != '\n' && i < key_size - 1) {
        key[i] = p[i];
        i++;
    }
    key[i] = 0;
    return 0;
}

// Send simple HTTP/1.1 101 Switching Protocols response with accept key
static int send_ws_handshake_response(int client_fd, const char *accept_key) {
    char response[512];
    int len = snprintf(response, sizeof(response),
        "HTTP/1.1 101 Switching Protocols\r\n"
        "Upgrade: websocket\r\n"
        "Connection: Upgrade\r\n"
        "Sec-WebSocket-Accept: %s\r\n"
        "\r\n",
        accept_key);
    return write(client_fd, response, len);
}

// Send a WebSocket frame
int ws_send_frame(int fd, uint8_t opcode, const void *payload, size_t payload_len) {
    uint8_t header[10];
    size_t header_len = 0;

    header[0] = 0x80 | (opcode & 0x0F);  // FIN=1 + opcode

    if (payload_len <= 125) {
        header[1] = (uint8_t)payload_len;
        header_len = 2;
    } else if (payload_len <= 65535) {
        header[1] = 126;
        header[2] = (payload_len >> 8) & 0xFF;
        header[3] = (payload_len) & 0xFF;
        header_len = 4;
    } else {
        // 64-bit length not supported in this example
        return -1;
    }

    if (write(fd, header, header_len) != (ssize_t)header_len) return -1;
    if (payload_len > 0 && write(fd, payload, payload_len) != (ssize_t)payload_len) return -1;

    return 0;
}

// Read exactly n bytes or return -1 on failure
static ssize_t read_nbytes(int fd, void *buf, size_t n) {
    size_t total = 0;
    ssize_t r;

    while (total < n) {
        r = read(fd, (char*)buf + total, n - total);
        if (r <= 0) return -1;
        total += r;
    }
    return total;
}

// Read and parse a WebSocket frame, handle masking, fragmentation, pings, pongs, and close.
/*
 * output parameters:
 *   payload_out: pointer to malloc'ed buffer with complete message payload (caller must free)
 *   payload_len_out: length of the complete message payload
 *   opcode_out: opcode of the first frame in the message (text or binary)
 *
 * Returns:
 *   1 on successful complete message read,
 *   0 on connection close frame received,
 *  -1 on error or protocol violation.
 */
int ws_recv_frame(int fd, uint8_t *opcode_out, unsigned char **payload_out, size_t *payload_len_out) {
    unsigned char header[2];
    unsigned char *message = NULL;
    size_t message_len = 0;
    size_t message_cap = 0;
    uint8_t message_opcode = 0;
    int fragmented = 0;

    while (1) {
        // Read 2-byte header
        if (read_nbytes(fd, header, 2) != 2) goto error;

        uint8_t fin = (header[0] & 0x80) != 0;
        uint8_t rsv1 = (header[0] & 0x40) != 0;
        uint8_t rsv2 = (header[0] & 0x20) != 0;
        uint8_t rsv3 = (header[0] & 0x10) != 0;
        uint8_t opcode = header[0] & 0x0F;
        uint8_t mask = (header[1] & 0x80) != 0;
        uint64_t payload_len = header[1] & 0x7F;

        // Check RSV bits must be zero unless extensions negotiated (not supported here)
        if (rsv1 || rsv2 || rsv3) goto error;

        // Validate opcode
        if ((opcode > 0xA) || (opcode >= 0x3 && opcode <= 0x7) || (opcode >= 0xB && opcode <= 0xF)) {
            // Reserved or unknown opcode
            goto error;
        }

        // Read extended payload length if needed
        if (payload_len == 126) {
            unsigned char ext[2];
            if (read_nbytes(fd, ext, 2) != 2) goto error;
            payload_len = (ext[0] << 8) | ext[1];
        } else if (payload_len == 127) {
            unsigned char ext[8];
            if (read_nbytes(fd, ext, 8) != 8) goto error;
            // For simplicity, support up to 32-bit lengths only
            if (ext[0] != 0 || ext[1] != 0 || ext[2] != 0 || ext[3] != 0) goto error;
            payload_len = ((uint64_t)ext[4] << 24) | ((uint64_t)ext[5] << 16) | ((uint64_t)ext[6] << 8) | ext[7];
        }

        // Mask bit must be set for client-to-server frames
        if (!mask) goto error;

        unsigned char masking_key[4];
        if (read_nbytes(fd, masking_key, 4) != 4) goto error;

        if (payload_len > WS_BUF_SIZE) goto error; // limit max payload for simplicity

        unsigned char buf[WS_BUF_SIZE];
        if (read_nbytes(fd, buf, (size_t)payload_len) != (ssize_t)payload_len) goto error;

        // Unmask the payload data
        for (uint64_t i = 0; i < payload_len; i++) {
            buf[i] ^= masking_key[i % 4];
        }

        // Handle opcodes
        if (opcode == OPCODE_CONTINUATION) {
            if (!fragmented) goto error; // continuation frame without start
            // Append to message
            if (message_len + payload_len > message_cap) {
                size_t newcap = (message_cap == 0) ? 4096 : message_cap * 2;
                while (newcap < message_len + payload_len) newcap *= 2;
                unsigned char *tmp = realloc(message, newcap);
                if (!tmp) goto error;
                message = tmp;
                message_cap = newcap;
            }
            memcpy(message + message_len, buf, (size_t)payload_len);
            message_len += (size_t)payload_len;
            if (fin) {
                fragmented = 0;
                *opcode_out = message_opcode;
                *payload_out = message;
                *payload_len_out = message_len;
                return 1; // full message received
            }
            continue;
        } else if (opcode == OPCODE_TEXT || opcode == OPCODE_BINARY) {
            if (fragmented) goto error; // new data frame while fragmented
            if (fin) {
                // Single-frame message; no fragmentation
                *opcode_out = opcode;
                unsigned char *single_msg = malloc((size_t)payload_len);
                if (!single_msg) goto error;
                memcpy(single_msg, buf, (size_t)payload_len);
                *payload_out = single_msg;
                *payload_len_out = (size_t)payload_len;
                return 1;
            } else {
                // Start fragmented message
                message_opcode = opcode;
                message_len = (size_t)payload_len;
                message_cap = message_len > 4096 ? message_len : 4096;
                message = malloc(message_cap);
                if (!message) goto error;
                memcpy(message, buf, (size_t)payload_len);
                fragmented = 1;
                continue;
            }
        } else if (opcode == OPCODE_PING) {
            // Send pong with same payload
            if (ws_send_frame(fd, OPCODE_PONG, buf, (size_t)payload_len) < 0) goto error;
            continue;
        } else if (opcode == OPCODE_PONG) {
            // Pong, usually no action needed
            continue;
        } else if (opcode == OPCODE_CLOSE) {
            // Client requests close
            // Optionally parse status code and reason here
            // Send close frame in reply
            ws_send_frame(fd, OPCODE_CLOSE, buf, (size_t)payload_len);
            return 0; // connection closed normally
        } else {
            goto error; // unknown opcode
        }
    }
error:
    if (message) free(message);
    return -1;
}

int ws_handshake(int fd) {
    char buffer[WS_BUF_SIZE];
    char client_key[256];

    // WebSocket handshake
    if (read_http_headers(fd, buffer, sizeof(buffer)) < 0) {
        printf("Fail to read http headers\n");
        return -1;
    }

    if (extract_sec_ws_key(buffer, client_key, sizeof(client_key)) < 0) {
        printf("Fail to extract WebSocket key\n");
        return -1;
    }

    char *accept_key = compute_ws_accept_key(client_key);
    if (!accept_key) {
        printf("Fail to compute WebSocket key\n");
        return -1;
    }

    if (send_ws_handshake_response(fd, accept_key) < 0) {
        printf("Handshake failed\n");
        return -1;
    }
    return 0;
}
