/* scanf, fscanf, sscanf: integer, character and string conversions */
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int fails;

static void
check(int ok, int line)
{
    if (!ok) {
        printf("scanftest line %d [FAIL]\n", line);
        ++fails;
    }
}
#define CHECK(x) check((x) != 0, __LINE__)

int
main(void)
{
    int a, b, c, n;
    unsigned u, o;
    long l;
    char s[32], t[32], ch[4];
    FILE *fp;

    /* the cases of c3/tests/parity-scanf.c (no floats) */
    n = sscanf("42 -7 word", "%d %d %s", &a, &b, s);
    CHECK(n == 3 && a == 42 && b == -7 && strcmp(s, "word") == 0);
    CHECK(sscanf("1234567", "%ld", &l) == 1 && l == 1234567L);
    CHECK(sscanf("ff 17", "%x %o", &u, &o) == 2 && u == 255 && o == 15);
    CHECK(sscanf("12345", "%3d%2d", &a, &b) == 2 && a == 123 && b == 45);
    CHECK(sscanf("skip 19Q", "%*s %d%c", &a, &ch[0]) == 2 && a == 19 && ch[0] == 'Q');
    CHECK(sscanf("0", "%ld", &l) == 1 && l == 0L);
    CHECK(sscanf("", "%ld", &l) == EOF);
    a = 123;
    CHECK(sscanf("  ", "%d", &a) == EOF && a == 123);
    CHECK(sscanf("", "%s", s) == EOF);

    /* %i takes the base from the prefix */
    CHECK(sscanf("0x1F 017 -12", "%i %i %i", &a, &b, &c) == 3
          && a == 31 && b == 15 && c == -12);
    CHECK(sscanf("0", "%i", &a) == 1 && a == 0);
    CHECK(sscanf("0X10", "%x", &a) == 1 && a == 16);
    /* a leading 0 makes %i octal, never %x; a width can end the number at the 0 */
    CHECK(sscanf("0ab +07570", "%x %6X", &u, &o) == 2 && u == 0xab && o == 0x7570);
    CHECK(sscanf("05", "%1i%d", &a, &b) == 2 && a == 0 && b == 5);
    CHECK(sscanf("08", "%i%d", &a, &b) == 2 && a == 0 && b == 8);
    /* unsigned and long extremes */
    CHECK(sscanf("65535", "%u", &u) == 1 && u == 65535U);
    CHECK(sscanf("-2147483647", "%ld", &l) == 1 && l == -2147483647L);
    CHECK(sscanf("+5", "%d", &a) == 1 && a == 5);
    /* a mismatch stops the scan; the count is what was assigned */
    a = b = 0;
    CHECK(sscanf("7 x", "%d %d", &a, &b) == 1 && a == 7 && b == 0);
    CHECK(sscanf("abc", "%d", &a) == 0);
    CHECK(sscanf("-", "%d", &a) == 0);      /* glibc: a sign alone is 0, not EOF */
    CHECK(sscanf("+", "%d", &a) == 0);
    CHECK(sscanf("0x", "%x", &a) == 1 && a == 0);
    /* literals, %%, %n */
    CHECK(sscanf("12:34", "%d:%d", &a, &b) == 2 && a == 12 && b == 34);
    CHECK(sscanf("50%", "%d%%", &a) == 1 && a == 50);
    CHECK(sscanf("5 %7", "%d%%%d", &a, &b) == 2 && a == 5 && b == 7);
    CHECK(sscanf(" ", "%%") == EOF);    /* %% skips white space first */
    CHECK(sscanf("  ab cd", " %s%n", s, &n) == 1 && strcmp(s, "ab") == 0 && n == 4);
    /* %c reads white space and takes a width; %s stops at it */
    CHECK(sscanf(" xy", "%c%2c", &ch[0], &ch[1]) == 2
          && ch[0] == ' ' && ch[1] == 'x' && ch[2] == 'y');
    CHECK(sscanf("hello world", "%3s%s", s, t) == 2
          && strcmp(s, "hel") == 0 && strcmp(t, "lo") == 0);
    /* a short read: the conversion counts, then end of input */
    CHECK(sscanf("5", "%d %d", &a, &b) == 1 && a == 5);
    /* a byte over 127 is not white space */
    CHECK(sscanf("\341x y", "%s", s) == 1 && strcmp(s, "\341x") == 0);

    /* %[ sets: ranges, ^, a first ']', a last '-'; no white space skipped */
    CHECK(sscanf("abc", "%[a-b]", s) == 1 && strcmp(s, "ab") == 0);
    CHECK(sscanf("xyz", "%[a-b]", s) == 0);
    CHECK(sscanf("", "%[a-b]", s) == EOF);
    CHECK(sscanf("]a-x", "%[]a-]", s) == 1 && strcmp(s, "]a-") == 0);
    CHECK(sscanf("abc def", "%[^ ]%n", s, &n) == 1 && strcmp(s, "abc") == 0 && n == 3);
    CHECK(sscanf(" ab", "%[ab]", s) == 0);
    CHECK(sscanf("key=value;", "%[^=]=%[^;]", s, t) == 2
          && strcmp(s, "key") == 0 && strcmp(t, "value") == 0);
    CHECK(sscanf("aaaa", "%2[a]%s", s, t) == 2 && strcmp(s, "aa") == 0 && strcmp(t, "aa") == 0);
    CHECK(sscanf("x9", "%*[a-z]%d", &a) == 1 && a == 9);
    /* as glibc: a backwards range is three characters; ranges chain */
    CHECK(sscanf("z.-q", "%[z-.]", s) == 1 && strcmp(s, "z.-") == 0);
    CHECK(sscanf("+(x", "%[ -*-x]", s) == 1 && strcmp(s, "+(x") == 0);
    CHECK(sscanf("-x", "%[a-b]", s) == 0);
    /* a short %c still counts (as glibc); no '\0' is written */
    ch[2] = 'z';
    CHECK(sscanf("ab", "%3c", ch) == 1 && ch[0] == 'a' && ch[1] == 'b' && ch[2] == 'z');

    /* fscanf from a file */
    fp = fopen("scan.tmp", "w");
    CHECK(fp != NULL);
    if (fp) {
        fputs("31 file 0x2a", fp);
        fclose(fp);
    }
    fp = fopen("scan.tmp", "r");
    CHECK(fp != NULL);
    if (fp) {
        CHECK(fscanf(fp, "%d %s %i", &a, s, &b) == 3
              && a == 31 && strcmp(s, "file") == 0 && b == 42);
        CHECK(fscanf(fp, "%d", &a) == EOF);
        fclose(fp);
    }
    unlink("scan.tmp");

    if (fails == 0)
        printf("scanftest [PASS]\n");
    return fails != 0;
}
