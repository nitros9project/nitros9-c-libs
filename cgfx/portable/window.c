#include "packet.h"

error_code _cgfx_dwset(path_id path, int type, int x, int y, int w, int h,
                       int fg, int bg, int border)
{
    /* A current-screen packet has no border byte. */
    if ((unsigned)type > 255) return 225;
    if (!type) SEND(27, 0x20, 0, x, y, w, h, fg, bg);
    SEND(27, 0x20, type, x, y, w, h, fg, bg, border);
}

error_code _cgfx_owset(path_id path, int save, int x, int y, int w, int h, int fg, int bg)
{
    SEND(27, 0x22, save, x, y, w, h, fg, bg);
}

error_code _cgfx_cwarea(path_id path, int x, int y, int w, int h)
{
    SEND(27, 0x25, x, y, w, h);
}

SIMPLE(select, 0x1b, 0x21)
SIMPLE(owend, 0x1b, 0x23)
SIMPLE(dwend, 0x1b, 0x24)
PAIR(pset, 0x2e)
SWITCH(lset, 0x2f)
SIMPLE(defcolr, 0x1b, 0x30)
PAIR(palette, 0x31)
SWITCH(fcolor, 0x32)
SWITCH(bcolor, 0x33)
SWITCH(border, 0x34)
SWITCH(scalesw, 0x35)
SWITCH(dwprotsw, 0x36)
PAIR(setgc, 0x39)
