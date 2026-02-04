#ifndef FRAME__H
#define FRAME__H

#include <stdint.h>
#include "client.h"

// Protocol constants
#define VERSION 1
#define CONTROL_QUERY 0x0
#define CONTROL_ANSWER 0x1

// Opcodes
#define OPCODE_READ_MAP  0x01
#define OPCODE_UPDATE_MAP 0x02
#define OPCODE_EXIT 0x03
#define OPCODE_MAP_DIMENSION 0x04

// Example ack opcode for map update
#define OPCODE_ACK_UPDATE 0x10

// Protocol frame header is 4 bytes:
// byte0: [version (4 bits) | control (4 bits)]
// byte1: opcode
// byte2-3: payload size (uint16_t, big-endian)

typedef struct {
    uint8_t version; // 4 bits only
    uint8_t control; // 4 bits only
    uint8_t opcode;
    uint16_t payload_size;
    uint8_t *payload;
} ProtocolFrame;

// Return a negative value on error, 0 on success, 1 if need to exit 
int handle_protocol_message(Client *c, const ProtocolFrame *frame);
int decode_frame(const uint8_t *buf, size_t buf_size, ProtocolFrame *frame);
void free_frame(ProtocolFrame *frame);

#endif // !FRAME__H
