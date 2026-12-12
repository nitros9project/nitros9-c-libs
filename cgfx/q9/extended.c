#include "packet.h"
#include <cgfx/extended.h>

static int valid(int x, int y) { return (unsigned)x < 320 && (unsigned)y < 200; }
static int region(int x, int y, int w, int h)
{
    return valid(x,y) && w > 0 && h > 0 && w <= 320-x && h <= 200-y;
}

error_code CGfxMode(path_id path, int mode)
{
    if ((unsigned)mode > CGFX_G2) return 225;
    SEND(27, 0x71, mode);
}
error_code PaletteRGB(path_id path, uint8_t index, uint8_t red, uint8_t green, uint8_t blue)
{
    SEND(27, 0x72, index, red, green, blue);
}
error_code CGfxClear(path_id path, uint8_t color) { SEND(27, 0x73, color); }
error_code CGfxPoint(path_id path, int x, int y, uint8_t color)
{
    if (!valid(x,y)) return 225;
    SEND(27, 0x74, WORD(x), y, color);
}
#define SEGMENT(name, code) \
    error_code name(path_id path, int x, int y, int x2, int y2, uint8_t color) \
    { \
        if (!valid(x,y) || !valid(x2,y2)) return 225; \
        SEND(27, code, WORD(x), y, WORD(x2), y2, color); \
    }
SEGMENT(CGfxLine, 0x75)
SEGMENT(CGfxBox, 0x76)
SEGMENT(CGfxBar, 0x77)

error_code CGfxCircle(path_id path, int x, int y, int radius, uint8_t color)
{
    if (!valid(x,y) || (unsigned)radius > 255) return 225;
    SEND(27, 0x78, WORD(x), y, radius, color);
}
error_code CGfxPresent(path_id path) { SEND(27, 0x7a); }
error_code CGfxGlyph(path_id path, int x, int y, int ch, uint8_t color)
{
    if (!valid(x,y) || (unsigned)ch > 127) return 225;
    SEND(27, 0x7b, WORD(x), y, ch, color);
}
error_code CGfxFill(path_id path, int x, int y, uint8_t color)
{
    if (!valid(x,y)) return 225;
    SEND(27, 0x7c, WORD(x), y, color);
}
error_code CGfxCopy(path_id path, int x, int y, int w, int h, int dx, int dy)
{
    if (!region(x,y,w,h) || !valid(dx,dy)) return 225;
    SEND(27, 0x7d, WORD(x), y, WORD(w), h, WORD(dx), dy);
}
error_code CGfxBlit(path_id path, int x, int y, int w, int h, int key,
                    const uint8_t *pixels, unsigned size)
{
    if (!pixels || !region(x,y,w,h) || key < -1 || key > 255 || size != (unsigned)(w*h))
        return 225;
    const uint8_t header[] = {27, key < 0 ? 0x79 : 0x7e, WORD(x), y, WORD(w), h, key};
    error_code err = cgfx_write_bytes(path, header, sizeof header - (key < 0));
    return err ? err : cgfx_write_bytes(path, pixels, size);
}

error_code DfnGPBufX(path_id path, uint8_t group, uint8_t buffer, uint32_t size)
{
    if (!group || group == 255 || !buffer || !size) return 225;
    SEND(27, 0x6d, group, buffer, WORD(size >> 16), WORD(size));
}
error_code GPLoadX(path_id path, uint8_t group, uint8_t buffer, uint8_t type,
                   uint16_t width, uint16_t height, uint32_t size)
{
    uint32_t stride = type == 8 ? (width+1u)/2 : width;
    if (!group || group == 255 || !buffer || !width || !height ||
        (type != 8 && type != 0x88) || stride*height != size) return 225;
    SEND(27, 0x6e, group, buffer, type, WORD(width), WORD(height), WORD(size >> 16), WORD(size));
}
