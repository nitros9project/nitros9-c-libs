/* Q9 native API boundary. Register conventions live in the Q9 SDK. */
#include "packet.h"
#include <cgfx/extended.h>
#include <programs/user.h>

error_code cgfx_write_bytes(path_id path, const uint8_t *data, unsigned count)
{
    if (count && !data) return 225;
    while (count) {
        unsigned chunk = count > 4096 ? 4096 : count;
        int64_t n = call3(Q9A_I_WRITE, path, (uintptr_t)data, chunk).value;
        if (n < 0) return (error_code)-n;
        if (!n || n > chunk) return 246;
        count -= n;
        data += n;
    }
    return 0;
}

/* cwrite is a bounded string operation. Use CGfxWrite for binary payloads. */
error_code CGfxWrite(path_id path, const void *data, unsigned count)
{
    return cgfx_write_bytes(path, data, count);
}
int cwrite(path_id path, const char *s, int n)
{
    if (n < 0 || (!s && n)) return -1;
    int len = 0;
    while (len < n && s[len]) ++len;
    return CGfxWrite(path, s, len) ? -1 : len;
}
error_code Flush(void) { return 0; }

void movemem(void *dest, const void *src, int bytes)
{
    uint8_t *d = dest;
    const uint8_t *s = src;
    if ((uintptr_t)d > (uintptr_t)s) {
        while (bytes > 0) { --bytes; d[bytes] = s[bytes]; }
    } else {
        for (int i = 0; i < bytes; ++i) d[i] = s[i];
    }
}

error_code _cgfx_gs_scsz(path_id path, int *x, int *y)
{
    if (!x || !y) return 225;
    int64_t size = call(Q9A_I_GETSTT, path, Q9A_SS_WSIZE).value;
    if (size < 0) return (error_code)-size;
    *x = size & 65535;
    *y = size >> 16;
    return 0;
}

error_code CGfxMouse(path_id path, cgfx_mouse *out)
{
    if (!out) return 225;
    struct q9a_mouse_state s;
    int64_t rc = call4(Q9A_I_GETSTT, path, Q9A_SS_MOUSE, (uintptr_t)&s, sizeof s).value;
    if (rc < 0) return (error_code)-rc;
    *out = (cgfx_mouse){s.connected, s.x, s.y, s.buttons, s.wheel, s.window};
    return 0;
}

error_code CGfxGroup(path_id path, uint32_t *group)
{
    if (!group) return 225;
    int64_t rc = call4(Q9A_I_GETSTT, path, Q9A_SS_GPGROUP, (uintptr_t)group, sizeof *group).value;
    return rc < 0 ? (error_code)-rc : 0;
}

error_code CGfxCanvasMouse(path_id path, cgfx_canvas_mouse *out)
{
    if (!out) return 225;
    struct q9a_canvas_mouse m;
    int64_t rc = call4(Q9A_I_GETSTT, path, Q9A_SS_CANVAS_MOUSE, (uintptr_t)&m, sizeof m).value;
    if (rc < 0) return (error_code)-rc;
    *out = (cgfx_canvas_mouse){m.inside,m.x,m.y,m.buttons,m.sequence,m.press_x,m.press_y};
    return 0;
}
