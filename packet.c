#include <string.h>
#include "packet.h"

static uint8_t checksum(const uint8_t *bytes, size_t len)
{
uint8_t sum = 0;
for (size_t i = 0; i < len; i++)
	sum = (uint8_t)(sum + bytes[i]);
return sum;
}

size_t packet_encode(const uint8_t *data, size_t len, uint8_t *out, size_t out_size)
{
if (len > MAX_PAYLOAD || out_size < len + OVERHEAD)
	return 0;  /*won't fit*/
out[0] = START_BYTE;
out[1] = (uint8_t)len;
memcpy(&out[2], data, len);
out[2 + len] = checksum(&out[1], len + 1);
return len + OVERHEAD; /*write bytes*/
}

int packet_decode(const uint8_t *in, size_t in_len, uint8_t *data, size_t data_size)
{
if (in_len < OVERHEAD  || in[0] != START_BYTE)
	return -1;
size_t len = in[1];

if (len > MAX_PAYLOAD || in_len != len + OVERHEAD || len > data_size)
	return -1;

if (checksum(&in[1], len + 1) != in[2 + len])
        return -1;

memcpy(data, &in[2], len);
return (int)len;
}
