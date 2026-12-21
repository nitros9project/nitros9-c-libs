/* scanf, fscanf, sscanf: %e %f %g (libcf; libc's scanf fails them) */
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int fails;

#ifdef _CMOC_VERSION_
#define RND(nearest, tozero) (tozero)
#else
#define RND(nearest, tozero) (nearest)
#endif

static void
check(int ok, int line)
{
    if (!ok) {
        printf("scanfftest line %d [FAIL]\n", line);
        ++fails;
    }
}
#define CHECK(x) check((x) != 0, __LINE__)

/* the IEEE single's bits, high byte first, as a long */
static unsigned long
bits(float f)
{
    unsigned char *b = (unsigned char *) &f;

    return ((unsigned long) b[0] << 24) | ((unsigned long) b[1] << 16)
           | ((unsigned) b[2] << 8) | b[3];
}

int
main(void)
{
    float f, g;
    double d;
    int a, n;
    char s[16];
    FILE *fp;

    /* every form strtod's decimal one has */
    CHECK(sscanf("1.5", "%f", &f) == 1 && f == 1.5f);
    CHECK(sscanf("-0.25", "%e", &f) == 1 && f == -0.25f);
    CHECK(sscanf("+12.5", "%g", &f) == 1 && f == 12.5f);
    CHECK(sscanf("1.5e3", "%E", &f) == 1 && f == 1500.0f);
    CHECK(sscanf("1E+5", "%G", &f) == 1 && f == 100000.0f);
    CHECK(sscanf("25e-2", "%f", &f) == 1 && f == 0.25f);
    CHECK(sscanf("1.", "%f", &f) == 1 && f == 1.0f);
    CHECK(sscanf(".5", "%f", &f) == 1 && f == 0.5f);
    CHECK(sscanf("1.e2", "%f", &f) == 1 && f == 100.0f);
    CHECK(sscanf("00012.50", "%f", &f) == 1 && f == 12.5f);
    CHECK(sscanf("7", "%f", &f) == 1 && f == 7.0f);
    /* rounded as the library's strtof rounds: to the nearest single
     * with wcc, toward zero with CMOC (its MC6839 control block,
     * mc6839-data.asm), so these differ in the last bit */
    CHECK(sscanf("0.1", "%f", &f) == 1 && bits(f) == RND(0x3dcccccdUL, 0x3dccccccUL));
    CHECK(sscanf("3.4028234e38", "%f", &f) == 1
          && bits(f) == RND(0x7f7fffffUL, 0x7f7ffffeUL));
    CHECK(sscanf("1.17549435e-38", "%f", &f) == 1
          && bits(f) == RND(0x00800000UL, 0x007fffffUL));
    /* more digits than a single holds, and big or tiny powers */
    CHECK(sscanf("123456789012345678901234567890", "%f", &f) == 1
          && bits(f) == RND(0x6fc77488UL, 0x6fc77487UL));
    CHECK(sscanf("0.000123456789012345678901234", "%f", &f) == 1
          && bits(f) == RND(0x3901742eUL, 0x3901742dUL));
#ifndef _CMOC_VERSION_
    /* too big: C leaves scanf's result undefined; wcc's strtof gives
     * inf (HUGE_VALF), CMOC's 0.1.99 a NaN, so not checked there */
    CHECK(sscanf("1e50", "%f", &f) == 1 && bits(f) == 0x7f800000UL);
    CHECK(sscanf("-9.1E650500393", "%f", &f) == 1 && bits(f) == 0xff800000UL);
#endif
    CHECK(sscanf("1e-50", "%f", &f) == 1 && bits(f) == 0);
    CHECK(sscanf("-0", "%f", &f) == 1 && bits(f) == 0x80000000UL);

    /* no number: a matching failure, or EOF before any input */
    f = 9.0f;
    CHECK(sscanf(".", "%f", &f) == 0 && f == 9.0f);
    CHECK(sscanf("-.", "%f", &f) == 0);
    CHECK(sscanf(".e5", "%f", &f) == 0);
    CHECK(sscanf("x1", "%f", &f) == 0);
    CHECK(sscanf("", "%f", &f) == EOF);
    CHECK(sscanf("  ", "%f", &f) == EOF);
    /* an e with no digits fails (C89's "100ergs"; glibc reads 1 here) */
    CHECK(sscanf("1e", "%f", &f) == 0 && f == 9.0f);
    CHECK(sscanf("1ex", "%f%s", &f, s) == 0);
    CHECK(sscanf("2e+", "%f", &f) == 0);

    /* where a number ends, and widths */
    CHECK(sscanf("12.5abc", "%f%s", &f, s) == 2 && f == 12.5f
          && strcmp(s, "abc") == 0);
    CHECK(sscanf("1.5.5", "%f%f", &f, &g) == 2 && f == 1.5f && g == 0.5f);
    CHECK(sscanf("123456", "%3f%f", &f, &g) == 2 && f == 123.0f && g == 456.0f);
    CHECK(sscanf("-.5", "%2f", &f) == 0);
    CHECK(sscanf("1e5", "%2f", &f) == 0);      /* "1e": cut at its e */
    CHECK(sscanf("  -2.5E-3x", "%f%n", &f, &n) == 1 && n == 9
          && bits(f) == 0xbb23d70aUL);

    /* with other conversions, '*', 'l' */
    CHECK(sscanf("3.5 7", "%f %d", &f, &a) == 2 && f == 3.5f && a == 7);
    CHECK(sscanf("1.25 2.5", "%*f %f", &f) == 1 && f == 2.5f);
    if (sizeof(double) == sizeof(float))     /* CMOC: a double is a single */
        CHECK(sscanf("0.75", "%lf", &d) == 1 && d == 0.75);

    /* fscanf: what stops a number stays in the stream */
    fp = fopen("scanff.tmp", "w");
    CHECK(fp != 0);
    fputs("6.5;-1e1 rest", fp);
    fclose(fp);
    fp = fopen("scanff.tmp", "r");
    CHECK(fp != 0);
    CHECK(fscanf(fp, "%f", &f) == 1 && f == 6.5f);
    CHECK(getc(fp) == ';');
    CHECK(fscanf(fp, "%e%s", &f, s) == 2 && f == -10.0f && strcmp(s, "rest") == 0);
    CHECK(fscanf(fp, "%f", &f) == EOF);
    fclose(fp);
    unlink("scanff.tmp");

    if (fails == 0)
        printf("scanfftest [PASS]\n");
    return fails != 0;
}
