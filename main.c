#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "packet.h"

int main(void)
{
const uint8_t msg[] = "hello";
uint8_t packet[MAX_PAYLOAD + OVERHEAD];
uint8_t result [MAX_PAYLOAD];

size_t n = packet_encode(msg, sizeof msg, packet, sizeof packet);
assert(n == sizeof msg + OVERHEAD);
assert(packet_decode(packet, n, result, sizeof result) == (int)sizeof msg);
assert(memcmp(msg, result, sizeof msg) == 0);

packet[2] ^= 0x01; /*corrupt one bit*/
assert(packet_decode(packet, n, result, sizeof result) == -1);

puts("All tests passed");
return 0;
}
