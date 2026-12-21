/*
 * scanf(format, ...), fscanf(stream, format, ...), sscanf(string, format, ...)
 *
 * Formatted input in portable C, for any compiler whose calling convention
 * puts the arguments on the stack in order (CMOC's, and wcc's, which uses
 * it; C3 still builds the older lib/scanf.a).  One scanner, _scan(), reads
 * through _scget()/_scunget(), which take characters from a stream or,
 * when scfp is 0, from a string.
 *
 * Conversions: %d %i %u %o %x %X %p %c %s %[ %n %%, '*' (assign nothing),
 * a field width, 'h' and 'l' (long).  %e %f %g %E %F %G go to _scflt(),
 * which libcf has (scflt.c) and libc only as a stub that fails
 * (scfdummy.c), as printf's %f goes to _pffloat.  _scget and _scunget
 * are global for it.
 *
 * The one place that depends on the calling convention: every argument
 * after the format is a pointer, so _scan() walks them as a char ** from
 * just past fmt, as va_start does on such a stack (CMOC's va_arg is a
 * function in CMOC's own library, which libc's programs don't link).  An
 * ABI passing arguments in registers needs stdarg there instead.
 */
#include <stdio.h>
#include <ctype.h>

/* _chcodes has 128 entries: EOF and bytes over 127 are not white */
#define SPACE(c) ((unsigned) (c) < 128 && isspace(c))

int _scflt(void *p, int width, int c);    /* void: libc has no float */

static FILE *scfp;              /* the stream, or 0 for sscanf's string */
static const char *scstr;       /* sscanf's string */
static int scnt;                /* characters read so far, for %n */

int
_scget(void)
{
    int c;

    if (scfp)
        c = getc(scfp);
    else if ((c = (unsigned char) *scstr) != 0)
        ++scstr;
    else
        c = EOF;
    if (c != EOF)
        ++scnt;
    return c;
}

void
_scunget(int c)
{
    if (c != EOF) {
        --scnt;
        if (scfp)
            ungetc(c, scfp);
        else
            --scstr;
    }
}

/* the next character that is not white space */
static int
scskip(void)
{
    int c;

    do
        c = _scget();            /* not in SPACE(): it reads c twice */
    while (SPACE(c));
    return c;
}

/*
 * Is c in the %[ set at s (just after the '[')?  As glibc: a ']' first is
 * a member; a '-' between two characters, the first not above the second,
 * is a range (so "a-c-e" is a to e); any other '-' is itself.
 */
static int
inset(int c, const char *s)
{
    int in, neg, prev, ch;

    in = neg = 0;
    prev = 256;                 /* no character before: no range */
    if (*s == '^') {
        neg = 1;
        ++s;
    }
    if (*s == ']') {
        in = c == ']';
        prev = ']';
        ++s;
    }
    while ((ch = (unsigned char) *s++) != 0 && ch != ']') {
        if (ch == '-' && *s && *s != ']' && prev <= (unsigned char) *s) {
            if (c >= prev && c <= (unsigned char) *s)
                in = 1;
        } else if (c == ch)
            in = 1;
        prev = ch;
    }
    return in ^ neg;
}

static int
_scan(const char *fmt, char **ap)
{
    int c, fc, n, width, lng, base, neg, any, d;
    unsigned long v;
    char *p;
    const char *set;

    n = scnt = 0;
    c = 0;
    while ((fc = (unsigned char) *fmt++) != 0) {
        if (SPACE(fc)) {
            _scunget(scskip());
            continue;
        }
        if (fc != '%' || *fmt == '%') {
            if (fc == '%') {    /* %% skips white space, as directives do */
                ++fmt;
                c = scskip();
            } else
                c = _scget();
            if (c != fc)
                goto fail;
            continue;
        }
        fc = *fmt++;
        p = 0;                  /* where the value goes: 0 for '*' */
        if (fc == '*')
            fc = *fmt++;
        else
            p = *ap++;
        width = 0;
        while (fc >= '0' && fc <= '9') {
            width = width * 10 + fc - '0';
            fc = *fmt++;
        }
        if (width == 0)
            width = 0x7fff;
        lng = 0;
        if (fc == 'l') {
            lng = 1;
            fc = *fmt++;
        } else if (fc == 'h')
            fc = *fmt++;

        if (fc == 'n') {
            if (p)
                *(int *) p = scnt;
            continue;
        }
        if (fc == 'c' || fc == 's' || fc == '[') {
            if (fc == '[') {            /* the set: fmt to its ']' */
                set = fmt;
                if (*fmt == '^')
                    ++fmt;
                if (*fmt == ']')        /* a first ']' is a member */
                    ++fmt;
                while (*fmt && *fmt++ != ']')
                    ;
            } else if (fc == 'c') {
                if (width == 0x7fff)
                    width = 1;
            } else if ((c = scskip()) == EOF)
                goto fail;
            else
                _scunget(c);
            any = 0;
            while (width && (c = _scget()) != EOF) {
                if (fc == 's' ? SPACE(c) : fc == '[' && !inset(c, set))
                    break;
                if (p)
                    *p++ = (char) c;
                any = 1;
                --width;
            }
            if (!any)
                goto fail;
            if (width)
                _scunget(c);
            if (p) {
                if (fc != 'c')
                    *p = 0;
                ++n;
            }
            continue;
        }

        if ((c = scskip()) == EOF)
            goto fail;
        if ((d = fc | 0x20) == 'e' || d == 'f' || d == 'g') {
            if (!_scflt(p, width, c))   /* %e %f %g %E %F %G */
                return n;
            if (p)
                ++n;
            continue;
        }
        switch (fc) {
        case 'd': base = 10; break;
        case 'i': base = 0; break;
        case 'u': base = 10; break;
        case 'o': base = 8; break;
        case 'x': case 'X': case 'p': base = 16; break;
        default: goto fail;
        }
        neg = 0;
        if (c == '-' || c == '+') {
            neg = c == '-';
            if (--width == 0 || (c = _scget()) == EOF)
                return n;       /* a sign alone: no match, not EOF */
        }
        any = 0;
        v = 0;
        if (c == '0' && (base == 0 || base == 16)) {
            any = 1;            /* "0" alone is a number */
            if (base == 0)
                base = 8;
            if (--width == 0)
                goto num;
            if (((c = _scget()) | 0x20) == 'x') {
                base = 16;      /* "0x" alone is 0, as glibc */
                if (--width == 0)
                    goto num;
                c = _scget();
            }
        } else if (base == 0)
            base = 10;
        while (width) {
            if (c >= '0' && c <= '9')
                d = c - '0';
            else if ((d = (c | 0x20) - 'a') >= 0 && d < 26)
                d += 10;
            else
                break;
            if (d >= base)
                break;
            v = v * base + d;
            any = 1;
            if (--width)
                c = _scget();
        }
        if (width)
            _scunget(c);
num:
        if (!any)
            goto fail;
        if (neg)
            v = -v;
        if (p) {
            if (lng)
                *(long *) p = v;
            else
                *(int *) p = (int) v;
            ++n;
        }
    }
    return n;

fail:
    _scunget(c);
    return (c == EOF && n == 0) ? EOF : n;
}

int
scanf(const char *fmt, ...)
{
    scfp = stdin;
    return _scan(fmt, (char **) (&fmt + 1));
}

int
fscanf(FILE *fp, const char *fmt, ...)
{
    scfp = fp;
    return _scan(fmt, (char **) (&fmt + 1));
}

int
sscanf(const char *s, const char *fmt, ...)
{
    scfp = 0;
    scstr = s;
    return _scan(fmt, (char **) (&fmt + 1));
}
