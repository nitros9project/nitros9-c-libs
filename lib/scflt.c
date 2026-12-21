/*
 * scanf's %e %f %g (libcf): read a decimal floating number, as strtod's
 * decimal form (sign, digits with at most one point, at least one digit,
 * then an optional exponent "e", sign, digits), at most width characters,
 * through scanf.c's _scget/_scunget, and store it in *p when p is not 0.
 * c is the field's first character, already read.  Returns 1, or 0 for
 * a matching failure.  As C89 says (its "100ergs"
 * example), an "e" with no digits after it is a failure, not the end of
 * the number.  No inf, nan or hex forms: atoff has none.
 *
 * The number goes to atoff as its significant digits and a power of ten,
 * "12345E-3" for "012.345": at most 19 digits (the MC6839's BCD
 * fraction; CMOC's strtof returns a NaN for more), any more
 * integer digits counted in the power, so no input overflows the buffer;
 * the power is kept within -99..99.
 */
extern float atoff(const char *s);
int _scget(void);
void _scunget(int c);

int
_scflt(float *p, int width, int c)
{
    char b[32];
    int n, k, ex, x, dig, xdig, neg, xneg;
    float f;

    n = k = ex = x = dig = xdig = neg = xneg = 0;
    /* k: 0 integer part, 1 after the point, 2 just after the e, 3 exponent */
    if (c == '-' || c == '+') {
        neg = c == '-';
        goto next;
    }
    for (;;) {
        if (c >= '0' && c <= '9') {
            if (k >= 2) {
                k = 3;
                xdig = 1;
                if (x < 1000)
                    x = x * 10 + c - '0';
            } else {
                dig = 1;
                if (n < 19 && (c != '0' || n)) {
                    b[n++] = (char) c;
                    ex -= k;            /* a digit after the point */
                } else if (n)
                    ex += 1 - k;        /* not kept: counts before the point */
                else
                    ex -= k;            /* a leading zero after the point */
            }
        } else if (c == '.' && k == 0)
            k = 1;
        else if ((c | 0x20) == 'e' && k < 2 && dig)
            k = 2;
        else if ((c == '-' || c == '+') && k == 2) {
            xneg = c == '-';
            k = 3;
        } else {
            _scunget(c);
            break;
        }
next:
        if (--width == 0)
            break;
        c = _scget();
    }
    if (!dig || (k >= 2 && !xdig))
        return 0;
    if (p) {
        ex += xneg ? -x : x;
        if (n == 0)
            b[n++] = '0';
        b[n++] = 'E';
        if (ex < 0) {
            b[n++] = '-';
            ex = -ex;
        }
        if (ex > 99)    /* 19 digits: inf above, 0 below -99; FPO9's */
            ex = 99;    /* fpdec gives 0 for a power over about 1000 */
        if (ex >= 10)
            b[n++] = (char) ('0' + ex / 10);
        b[n++] = (char) ('0' + ex % 10);
        b[n] = 0;
        f = atoff(b);
        if (neg)        /* the sign bit, so "-0" is -0: wcc's -f of 0 is 0 */
            *(unsigned char *) &f ^= 0x80;
        *p = f;
    }
    return 1;
}
