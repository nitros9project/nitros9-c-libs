#include "packet.h"

error_code _cgfx_dfngpbuf(path_id path, int group, int buffer, int size)
{
    if ((unsigned)size > 65535) return 225;
    SEND(27, 0x29, group, buffer, WORD(size));
}

PAIR(kilbuf, 0x2a)

/* Historical GPLoad emits only the header. The caller supplies size bytes. */
error_code _cgfx_gpload(path_id path, int group, int buffer, int type, int w, int h, int size)
{
    if ((unsigned)size > 65535 || (unsigned)w > 65535 || (unsigned)h > 65535) return 225;
    SEND(27, 0x2b, group, buffer, type, WORD(w), WORD(h), WORD(size));
}

error_code _cgfx_getblk(path_id path, int group, int buffer, int x, int y, int w, int h)
{
    SEND(27, 0x2c, group, buffer, WORD(x), WORD(y), WORD(w), WORD(h));
}

error_code _cgfx_putblk(path_id path, int group, int buffer, int x, int y)
{
    SEND(27, 0x2d, group, buffer, WORD(x), WORD(y));
}
