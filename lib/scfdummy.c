/*
 * scanf's %e %f %g in libc, which has no floats: no match, and c, the
 * field's first character, back to the input.
 * libcf has the real one (scflt.c), as printf's %f has pffdummy/pffinit.
 */
void _scunget(int c);

int
_scflt(void *p, int width, int c)
{
    _scunget(c);
    return 0;
}
