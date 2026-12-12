#ifndef Q9_CGFX_EXTENDED_H
#define Q9_CGFX_EXTENDED_H
#include <cgfx.h>
#include <stdint.h>

enum { CGFX_TEXT, CGFX_G1, CGFX_G2 };
typedef struct {
    uint32_t connected, x, y, buttons, wheel, window;
} cgfx_mouse;
typedef struct {
    uint32_t inside, x, y, buttons, sequence, press_x, press_y;
} cgfx_canvas_mouse;
error_code CGfxCanvasMouse(path_id, cgfx_canvas_mouse *);

/* Q9 display extensions. Coordinates are canvas pixels. */
/* An optional scratch group lasts for the foreground window session. */
error_code CGfxGroup(path_id, uint32_t *group);
error_code DfnGPBufX(path_id, uint8_t group, uint8_t buffer, uint32_t size);
error_code GPLoadX(path_id, uint8_t group, uint8_t buffer, uint8_t type,
                   uint16_t width, uint16_t height, uint32_t size);
error_code CGfxWrite(path_id, const void *, unsigned count);
error_code CGfxMode(path_id, int mode);
error_code PaletteRGB(path_id, uint8_t index, uint8_t red, uint8_t green, uint8_t blue);
error_code CGfxClear(path_id, uint8_t color);
error_code CGfxPoint(path_id, int x, int y, uint8_t color);
error_code CGfxLine(path_id, int x, int y, int x2, int y2, uint8_t color);
error_code CGfxBox(path_id, int x, int y, int x2, int y2, uint8_t color);
error_code CGfxBar(path_id, int x, int y, int x2, int y2, uint8_t color);
error_code CGfxCircle(path_id, int x, int y, int radius, uint8_t color);
error_code CGfxPresent(path_id);
error_code CGfxGlyph(path_id, int x, int y, int ch, uint8_t color);
error_code CGfxFill(path_id, int x, int y, uint8_t color);
error_code CGfxCopy(path_id, int x, int y, int w, int h, int dx, int dy);
/* Supply exactly w*h row-major bytes. Key -1 is opaque, 0..255 transparent. */
error_code CGfxBlit(path_id, int x, int y, int w, int h, int key,
                    const uint8_t *pixels, unsigned size);
error_code CGfxMouse(path_id, cgfx_mouse *);
#endif
