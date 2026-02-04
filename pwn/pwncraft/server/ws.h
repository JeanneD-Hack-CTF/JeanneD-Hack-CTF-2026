#ifndef WS__H
#define WS__H

#include <stdint.h>

// Max WebSocket frame size
#define WS_BUF_SIZE         4096

// Frame opcodes
#define OPCODE_CONTINUATION 0x0
#define OPCODE_TEXT         0x1
#define OPCODE_BINARY       0x2
#define OPCODE_CLOSE        0x8
#define OPCODE_PING         0x9
#define OPCODE_PONG         0xA

int ws_handshake(int fd);

int ws_recv_frame(int fd, uint8_t *opcode_out, unsigned char **payload_out, size_t *payload_len_out);

int ws_send_frame(int fd, uint8_t opcode, const void *payload, size_t payload_len);

#endif // !WS__H
