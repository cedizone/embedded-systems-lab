/* Serial packets: sends sensor data over a noisy wire and rejects damage.
 * Frame: 0x7E, length, payload, CRC-8. The receiver works one byte at a
 * time, so it can run inside a UART interrupt.
 */
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum { START = 0x7E, MAX_PAYLOAD = 32 };

uint8_t crc8(const uint8_t *data, int n) {
    uint8_t crc = 0;
    while (n--) {
        crc ^= *data++;
        for (int i = 0; i < 8; i++) crc = crc & 0x80 ? (uint8_t)(crc << 1 ^ 0x07) : (uint8_t)(crc << 1);
    }
    return crc;
}

int packet_build(const uint8_t *payload, uint8_t n, uint8_t *out) {
    if (n == 0 || n > MAX_PAYLOAD) return 0;
    out[0] = START;
    out[1] = n;
    memcpy(out + 2, payload, n);
    out[2 + n] = crc8(payload, n);
    return n + 3;
}

typedef struct { int state, got; uint8_t length, buffer[MAX_PAYLOAD]; } Receiver;

/* Returns true when a complete, undamaged packet is in r->buffer. */
bool receiver_byte(Receiver *r, uint8_t b) {
    switch (r->state) {
    case 0:
        if (b == START) r->state = 1;
        return false;
    case 1:
        if (b == 0 || b > MAX_PAYLOAD) { r->state = b == START; return false; }
        r->length = b;
        r->got = 0;
        r->state = 2;
        return false;
    case 2:
        r->buffer[r->got++] = b;
        if (r->got == r->length) r->state = 3;
        return false;
    default:
        r->state = 0;
        return b == crc8(r->buffer, r->length);
    }
}

int main(void) {
    assert(crc8((const uint8_t *)"123456789", 9) == 0xF4); /* published check value */
    uint8_t wire[64];
    const uint8_t reading[] = {21, 5, 60};
    int n = packet_build(reading, 3, wire), good = 0;
    Receiver r = {0};
    receiver_byte(&r, 0x11); /* line noise before the packet */
    for (int i = 0; i < n; i++) good += receiver_byte(&r, wire[i]);
    assert(good == 1 && memcmp(r.buffer, reading, 3) == 0);
    int caught = 0;
    for (int bit = 0; bit < 32; bit++) { /* flip every payload and CRC bit in turn */
        uint8_t bad[64];
        memcpy(bad, wire, sizeof bad);
        bad[2 + bit / 8] ^= (uint8_t)(1 << bit % 8);
        Receiver q = {0};
        bool accepted = false;
        for (int i = 0; i < n; i++) accepted |= receiver_byte(&q, bad[i]);
        caught += !accepted;
    }
    printf("good packet received, %d of 32 damaged packets rejected\n", caught);
    assert(caught == 32);
    puts("serial_packets: all checks passed");
    return 0;
}
