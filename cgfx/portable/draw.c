#include "packet.h"

#define XY(name, code) error_code _cgfx_##name(path_id path, int x, int y) \
    { SEND(27, code, WORD(x), WORD(y)); }

XY(setdptr, 0x40)
XY(rsetdptr, 0x41)
XY(point, 0x42)
XY(rpoint, 0x43)
XY(line, 0x44)
XY(rline, 0x45)
XY(linem, 0x46)
XY(rlinem, 0x47)
XY(box, 0x48)
XY(rbox, 0x49)
XY(bar, 0x4a)
XY(rbar, 0x4b)
XY(putgc, 0x4e)
SIMPLE(ffill, 27, 0x4f)
XY(ellipse, 0x51)

error_code _cgfx_circle(path_id path, int radius)
{
    SEND(27, 0x50, WORD(radius));
}

error_code _cgfx_arc(path_id path, int rx, int ry, int x1, int y1, int x2, int y2)
{
    SEND(27, 0x52, WORD(rx), WORD(ry), WORD(x1), WORD(y1), WORD(x2), WORD(y2));
}
