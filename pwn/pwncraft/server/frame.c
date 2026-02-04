#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h> // for htons, ntohs

#include "frame.h"
#include "ws.h"

// Encode frame into a buffer for sending over WebSocket binary frame
// Returns allocated buffer and output size
uint8_t *encode_frame(const ProtocolFrame *frame, size_t *out_size) {
    *out_size = 4 + frame->payload_size;
    uint8_t *buf = malloc(*out_size);
    if (!buf) return NULL;

    buf[0] = ((frame->version & 0x0F) << 4) | (frame->control & 0x0F);
    buf[1] = frame->opcode;
    uint16_t siz = htons(frame->payload_size);
    memcpy(buf + 2, &siz, 2);

    if (frame->payload_size > 0 && frame->payload != NULL) {
        memcpy(buf + 4, frame->payload, frame->payload_size);
    }

    return buf;
}

// Decode a buffer into ProtocolFrame (assumes buffer is at least 4 bytes)
int decode_frame(const uint8_t *buf, size_t buf_size, ProtocolFrame *frame) {
    if (buf_size < 4) return -1;
    frame->version = (buf[0] >> 4) & 0x0F;
    frame->control = buf[0] & 0x0F;
    frame->opcode = buf[1];
    frame->payload_size = ntohs(*(uint16_t *)(buf + 2));

    if (4U + frame->payload_size > buf_size) return -1;

    if (frame->payload_size > 0) {
        frame->payload = malloc(frame->payload_size);
        if (!frame->payload) return -1;
        memcpy(frame->payload, buf + 4, frame->payload_size);
    } else {
        frame->payload = NULL;
    }
    return 0;
}

void free_frame(ProtocolFrame *frame) {
    if (frame->payload) free(frame->payload);
    frame->payload = NULL;
}

int handle_protocol_message(Client *c, const ProtocolFrame *frame) {
  if (frame->version != VERSION) {
    log_client(c, "Unsupported protocol version %d\n", frame->version);
    return -1;
  }

  log_client(c, "Received frame: version=%d control=%x opcode=%x payload_size=%d\n",
         frame->version, frame->control, frame->opcode, frame->payload_size);

  switch (frame->opcode) {
    case OPCODE_READ_MAP: {
      if (frame->payload_size != 4) {
        log_client(c, "Read map request invalid size %d\n", frame->payload_size);
        return -1;
      }
      uint8_t x = frame->payload[0];
      uint8_t y = frame->payload[1];
      uint8_t width = frame->payload[2];
      uint8_t height = frame->payload[3];

      // Missing check resulting in OOB Read 
      /* if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return;
      if (x + width > c->width) width = c->width - x;
      if (y + height > c->height) height = c->height - y; */

      size_t pl_size = 2 + width * height;
      int8_t *resp_pl = malloc(pl_size);
      if (!resp_pl) return -1;
      resp_pl[0] = width;
      resp_pl[1] = height;

      for (uint8_t row = 0; row < height; row++) {
        for (uint8_t col = 0; col < width; col++) {
          resp_pl[2 + ((row * width) + col)] = c->map[(y+row) * width + x+col]; 
        }
      }

      ProtocolFrame resp = {
        .version = VERSION,
        .control = CONTROL_ANSWER,
        .opcode = OPCODE_READ_MAP,
        .payload_size = pl_size,
        .payload = resp_pl,
      };

      size_t out_len;
      uint8_t *out_buf = encode_frame(&resp, &out_len);
      if (out_buf) {
        ws_send_frame(c->client_fd, OPCODE_BINARY, out_buf, out_len);
        free(out_buf);
      }
      free(resp_pl);
      break;
    }
    case OPCODE_MAP_DIMENSION: {
      int8_t resp_pl[2];
      resp_pl[0] = c->width;
      resp_pl[1] = c->height;

      ProtocolFrame resp = {
        .version = VERSION,
        .control = CONTROL_ANSWER,
        .opcode = OPCODE_MAP_DIMENSION,
        .payload_size = 2,
        .payload = resp_pl,
      };

      size_t out_len;
      uint8_t *out_buf = encode_frame(&resp, &out_len);
      if (out_buf) {
        ws_send_frame(c->client_fd, OPCODE_BINARY, out_buf, out_len);
        free(out_buf);
      }
      break;
    }
    case OPCODE_UPDATE_MAP: {
      if (frame->payload_size != 3) {
        log_client(c, "Update map payload size invalid\n");
        return -1;
      }
      uint8_t x = frame->payload[0];
      uint8_t y = frame->payload[1];
      uint8_t val = frame->payload[2];

      // Missing check resulting in OOB Write
      /* if (x >= MAP_WIDTH || y >= MAP_HEIGHT) return; */
      c->map[y * c->width + x] = val;

      ProtocolFrame ack = {
        .version = VERSION,
        .control = CONTROL_ANSWER,
        .opcode = OPCODE_ACK_UPDATE,
        .payload_size = 0,
        .payload = NULL,
      };
      size_t out_len;
      uint8_t *out_buf = encode_frame(&ack, &out_len);
      if (out_buf) {
        ws_send_frame(c->client_fd, OPCODE_BINARY, out_buf, out_len);
        free(out_buf);
      }
      break;
    }
    case OPCODE_EXIT: {
      // Close requested by client, respond then close connection in main loop
      ProtocolFrame close_frame = {
        .version = VERSION,
        .control = CONTROL_ANSWER,
        .opcode = OPCODE_EXIT,
        .payload_size = 0,
        .payload = NULL,
      };
      size_t out_len;
      uint8_t *out_buf = encode_frame(&close_frame, &out_len);
      if (out_buf) {
        ws_send_frame(c->client_fd, OPCODE_BINARY, out_buf, out_len);
        free(out_buf);
      }
      // Caller will close connection after return
      return 1;
    }
    default:
      log_client(c, "Unknown protocol opcode %02x\n", frame->opcode);
      return -1;
  }
  return 0;
}
