#include <assert.h>
#include <cgfx/extended.h>
#include <programs/user.h>
#include "fixture.h"

static uint8_t bytes[65536];
static unsigned used, calls;
static int failure;
struct result call3(unsigned op, unsigned path, uintptr_t data, unsigned count)
{
    assert(op == Q9A_I_WRITE && path == 7 && count <= 4096 && count);
    ++calls;
    if (failure) return (struct result){failure == 1 ? 0 : -failure};
    if (count > 1023) count = 1023;
    assert(used + count <= sizeof bytes);
    for (unsigned i=0; i<count; ++i) bytes[used++] = ((uint8_t *)data)[i];
    return (struct result){count};
}
struct result call(unsigned op, unsigned path, unsigned code)
{
    assert(op == Q9A_I_GETSTT && path == 7 && code == Q9A_SS_WSIZE);
    return (struct result){(24 << 16) | 80};
}
struct result call4(unsigned op, unsigned path, unsigned code, uintptr_t addr, unsigned size)
{
    if (code == Q9A_SS_CANVAS_MOUSE) {
        assert(op == Q9A_I_GETSTT && path == 7 && size == sizeof(struct q9a_canvas_mouse));
        *(struct q9a_canvas_mouse *)addr = (struct q9a_canvas_mouse){0,0,0,0,7,301,182};
        return (struct result){0};
    }
    if (code == Q9A_SS_GPGROUP) {
        assert(op == Q9A_I_GETSTT && path == 7 && size == 4);
        *(uint32_t *)addr = 199;
        return (struct result){0};
    }
    assert(op == Q9A_I_GETSTT && path == 7 && code == Q9A_SS_MOUSE);
    assert(size == sizeof(struct q9a_mouse_state));
    *(struct q9a_mouse_state *)addr = (struct q9a_mouse_state){1, 123, 456, 2, 0, 4};
    return (struct result){0};
}

static void check(const void *data, unsigned size)
{
    assert(used == size);
    for (unsigned i=0; i<size; ++i) assert(bytes[i] == ((const uint8_t *)data)[i]);
    used = calls = 0;
}

int main(void)
{
    assert(!DfnGPBuf(7,2,3,0x1234));
    assert(!KilBuf(7,4,5));
    assert(!GPLoad(7,6,7,8,9,10,11));
    assert(!GetBlk(7,12,13,14,15,16,17));
    assert(!PutBlk(7,18,19,20,21));
    assert(!DWSet(7,1,2,3,4,5,6,7,8));
    assert(!SetDPtr(7,22,23));
    assert(!_cgfx_fcolor(7,24));
    assert(!Flush());
    check(expected, sizeof expected);

    assert(!DWSet(7,0,1,2,3,4,5,6,7));
    assert(!RLine(7,-2,256));
    assert(!CurXY(7,0,23));
    assert(!CurOff(7));
    assert(!DWEnd(7));
    const uint8_t legacy[] = {27,32,0,1,2,3,4,5,6,27,69,255,254,1,0,2,32,55,5,32,27,36};
    check(legacy, sizeof legacy);

    const uint8_t pixels[] = {0,13,27,255};
    assert(!CGfxMode(7,CGFX_G2));
    assert(!PaletteRGB(7,32,1,2,3));
    assert(!CGfxBlit(7,318,198,2,2,255,pixels,4));
    assert(!CGfxPresent(7));
    const uint8_t ext[] = {27,113,2,27,114,32,1,2,3,27,126,1,62,198,0,2,2,255,0,13,27,255,27,122};
    check(ext, sizeof ext);

    assert(CGfxBlit(7,319,0,2,2,-1,pixels,4) == 225);
    assert(CGfxBlit(7,0,0,2,2,-1,pixels,3) == 225);
    assert(CGfxMode(7,3) == 225 && GPLoad(7,2,3,8,32,32,65536) == 225);
    assert(!calls);
    uint32_t group;
    assert(!CGfxGroup(7,&group) && group == 199);
    assert(!DfnGPBufX(7,group,1,196608));
    assert(!GPLoadX(7,group,1,0x88,512,384,196608));
    const uint8_t large[] = {27,109,199,1,0,3,0,0,27,110,199,1,136,2,0,1,128,0,3,0,0};
    check(large, sizeof large);
    assert(GPLoadX(7,group,1,8,32,32,511)==225 && !calls);
    static uint8_t frame[64000];
    frame[63999] = 17;
    assert(!CGfxBlit(7,0,0,320,200,-1,frame,sizeof frame));
    assert(used == 64008 && bytes[1] == 0x79 && bytes[64007] == 17 && calls > 60);
    used = 0;
    assert(cwrite(7,"x\0y",3) == 1 && used == 1);
    failure = 203;
    assert(Clear(7) == 203);
    failure = 1;
    assert(Clear(7) != 0);
    int w, h;
    cgfx_mouse m;
    assert(!_gs_scsz(7,&w,&h) && w == 80 && h == 24);
    assert(!CGfxMouse(7,&m) && m.window == 4 && m.x == 123 && m.buttons == 2);
    cgfx_canvas_mouse click;
    assert(!CGfxCanvasMouse(7,&click) && !click.inside && click.sequence == 7);
    assert(click.press_x == 301 && click.press_y == 182);
    char s[] = "abcdef";
    movemem(s+1,s,5);
    assert(s[1]=='a' && s[5]=='e');
    return 0;
}
