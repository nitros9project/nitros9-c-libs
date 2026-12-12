# CGFX for Q9

The Q9 target builds a static library and a header view of the existing CGFX
API. The display encoders in `cgfx/portable` are C implementations of the
protocol used by Mike Sweet's CGFX library. The Q9 adapter uses the platform
SDK for raw writes and status requests. No framebuffer or board API is used.

From the repository root, set Q9_ROOT to the directory containing Q9-OS
and Q9-Tools. The default target uses Clang and llvm-ar for ARM64.

```sh
make -C cgfx/q9 Q9_ROOT=/path/to/Q9 all test
```

Add `cgfx/q9/build/include` to the application's include paths and put
`cgfx/q9/build/libcgfx.a` after application objects when linking. Override
KERNEL and TOOLS for other SDK locations, Q9_CC and Q9_AR for the toolchain,
and OUT for a separate build directory. Each target needs its own OUT.

## Supported interface

The build selects prototypes from `cgfx/include/cgfx.h` and aliases from
`c3/cgfx_names.json`. Include <cgfx.h> for text, window, palette, drawing,
font selection, GP buffer commands, screen size and unbuffered output.
Define CGFX_NO_ALIASES before including it to use only the long names.
Display functions return zero on success or a positive OS error. Flush
has no pending bytes. Use cwrite for bounded strings and CGfxWrite for
binary data. GPLoad sends the header only. The caller must immediately
supply the declared number of bytes on the same path.

Include <cgfx/extended.h> for native Q9 indexed graphics. For example,

```c
#include <cgfx/extended.h>

error_code badge(path_id path)
{
    error_code err = CGfxMode(path, CGFX_G2);
    if (!err) err = PaletteRGB(path, 32, 18, 190, 214);
    if (!err) err = CGfxBar(path, 24, 24, 295, 175, 32);
    if (!err) err = CGfxPresent(path);
    return err;
}
```

G1 and G2 use a 320 by 200 canvas with 16 and 256 palette entries.
CGfxMouse reports Q9 screen coordinates and window identity. It does
not implement the CoCo mouse packet. Writes to the same path must be
serialized by the caller, especially during block transfers.

With Q9 native I/O ABI 22, CGfxGroup requests a temporary group for
the foreground session. DfnGPBufX and GPLoadX use 32-bit lengths. After
GPLoadX send the declared data with CGfxWrite. Type 8 packs the left
pixel into the high nibble and pads each row to a byte. Type 0x88
uses one palette index per byte. The
Q9 profile currently excludes Multi-Vue widgets, sound and alarms, and
higher-resolution and true-color modes.

The host test compares actual packets against the C3 parity fixture
and checks partial writes, error returns, status results and sprite
payloads under AddressSanitizer and UndefinedBehaviorSanitizer.

CGfxCanvasMouse returns the current pointer in local 320×200 pixels.
Check inside before using x and y. Save sequence at startup and act on
changes using press_x and press_y. They retain the most recent left
press even if the button has already been released. Frames, black bars
and covered areas do not receive clicks.
