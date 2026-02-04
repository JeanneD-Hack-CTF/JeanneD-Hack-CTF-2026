#ifndef SHA1__H
#define SHA1__H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t state[5];
    uint64_t count;
    unsigned char buffer[64];
} SHA1_CTX;

void sha1_transform(uint32_t state[5], const unsigned char buffer[64]);
void SHA1_Init(SHA1_CTX *context);
void SHA1_Update(SHA1_CTX *context, const unsigned char *data, size_t len);
void SHA1_Final(unsigned char digest[20], SHA1_CTX *context);

#endif // !SHA1__H
