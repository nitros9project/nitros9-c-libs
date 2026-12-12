/* OS-9 display packets use big-endian words irrespective of host byte order. */
#ifndef CGFX_PACKET_H
#define CGFX_PACKET_H
#include <cgfx.h>
#include <stdint.h>

error_code cgfx_write_bytes(path_id path, const uint8_t *data, unsigned count);
#define WORD(n) (uint8_t)((uint16_t)(n) >> 8), (uint8_t)(n)
#define SEND(...) do { \
    const uint8_t packet[] = {__VA_ARGS__}; \
    return cgfx_write_bytes(path, packet, sizeof packet); \
} while (0)
#define SIMPLE(name, ...) error_code _cgfx_##name(path_id path) { SEND(__VA_ARGS__); }
#define SWITCH(name, code) error_code _cgfx_##name(path_id path, int n) { SEND(27, code, n); }
#define PAIR(name, code) error_code _cgfx_##name(path_id path, int a, int b) { SEND(27, code, a, b); }
#endif
