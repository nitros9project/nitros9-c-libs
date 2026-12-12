#include "packet.h"

SIMPLE(curhome, 1)
SIMPLE(curon, 5, 0x21)
SIMPLE(curoff, 5, 0x20)
SIMPLE(curlft, 8)
SIMPLE(currght, 6)
SIMPLE(curup, 9)
SIMPLE(curdwn, 10)
SIMPLE(erline, 3)
SIMPLE(ereoline, 4)
SIMPLE(ereoscrn, 11)
SIMPLE(clear, 12)
SIMPLE(bell, 7)
SIMPLE(crrtn, 13)
SIMPLE(revon, 31, 0x20)
SIMPLE(revoff, 31, 0x21)
SIMPLE(undlnon, 31, 0x22)
SIMPLE(undlnoff, 31, 0x23)
SIMPLE(blnkon, 31, 0x24)
SIMPLE(blnkoff, 31, 0x25)
SIMPLE(insline, 31, 0x30)
SIMPLE(delline, 31, 0x31)

error_code _cgfx_curxy(path_id path, int x, int y)
{
    if ((unsigned)x > 223 || (unsigned)y > 223) return 225;
    SEND(2, x + 32, y + 32);
}

PAIR(font, 0x3a)
SWITCH(tcharsw, 0x3c)
SWITCH(boldsw, 0x3d)
SWITCH(propsw, 0x3f)
