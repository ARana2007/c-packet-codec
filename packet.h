#ifndef PACKET_H
#define PACKET_H

#include <stddef.h>
#include <stdint.h>

/* start, length, checksum */
#define START_BYTE 0xAA
#define MAX_PAYLOAD 64
#define OVERHEAD 3

size_t packet_encode(const uint8_t *data, size_t len, uint8_t *out, size_t out_size);
int packet_decode(const uint8_t *in, size_t in_len, uint8_t *data, size_t data_size);
#endif

