#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

typedef void (*kout_fn)(char c, void *ctx);

/* Flags for formatting */
#define FMT_ZERO    (1 << 0)
#define FMT_LEFT    (1 << 1)
#define FMT_PLUS    (1 << 2)
#define FMT_SPACE   (1 << 3)
#define FMT_ALT     (1 << 4)
#define FMT_UPPER   (1 << 5)

static int k_isdigit(char c) { return c >= '0' && c <= '9'; }
static size_t k_strlen(const char *s) {
    size_t len = 0;
    while (s[len]) len++;
    return len;
}

static int kput_pad(kout_fn out, void *ctx, char c, int count) {
    int written = 0;
    while (count-- > 0) {
        out(c, ctx);
        written++;
    }
    return written;
}

static int kput_num(kout_fn out, void *ctx, uint64_t val, int base, int is_neg, int width, int flags) {
    char buf[65];
    const char *digits = (flags & FMT_UPPER) ? "0123456789ABCDEF" : "0123456789abcdef";
    int i = 0, written = 0;
    uint64_t orig_val = val;

    if (val == 0) {
        buf[i++] = '0';
    } else {
        while (val > 0) {
            buf[i++] = digits[val % (uint64_t)base];
            val /= (uint64_t)base;
        }
    }

    char sign = 0;
    if (is_neg) sign = '-';
    else if (flags & FMT_PLUS) sign = '+';
    else if (flags & FMT_SPACE) sign = ' ';

    const char *prefix = "";
    int prefix_len = 0;
    if ((flags & FMT_ALT) && (orig_val != 0 || base == 16)) {
        if (base == 16) {
            prefix = (flags & FMT_UPPER) ? "0X" : "0x";
            prefix_len = 2;
        } else if (base == 2) {
            prefix = "0b";
            prefix_len = 2;
        } else if (base == 8) {
            prefix = "0";
            prefix_len = 1;
        }
    }

    int total_len = i + (sign ? 1 : 0) + prefix_len;
    int pad_len = (width > total_len) ? (width - total_len) : 0;

    if (!(flags & FMT_LEFT) && !(flags & FMT_ZERO))
        written += kput_pad(out, ctx, ' ', pad_len);

    if (sign) { out(sign, ctx); written++; }
    for (int p = 0; p < prefix_len; p++) { out(prefix[p], ctx); written++; }

    if (!(flags & FMT_LEFT) && (flags & FMT_ZERO))
        written += kput_pad(out, ctx, '0', pad_len);

    while (i > 0) { out(buf[--i], ctx); written++; }

    if (flags & FMT_LEFT)
        written += kput_pad(out, ctx, ' ', pad_len);

    return written;
}

int kvformat(kout_fn out, void *ctx, const char *fmt, va_list args) {
    int count = 0;

    while (*fmt) {
        if (*fmt != '%') {
            out(*fmt++, ctx);
            count++;
            continue;
        }
        fmt++;

        int flags = 0;
        while (*fmt) {
            if (*fmt == '0') flags |= FMT_ZERO;
            else if (*fmt == '-') flags |= FMT_LEFT;
            else if (*fmt == '+') flags |= FMT_PLUS;
            else if (*fmt == ' ') flags |= FMT_SPACE;
            else if (*fmt == '#') flags |= FMT_ALT;
            else break;
            fmt++;
        }
        if (flags & FMT_LEFT) flags &= ~FMT_ZERO;

        int width = 0;
        if (*fmt == '*') {
            width = va_arg(args, int);
            if (width < 0) { flags |= FMT_LEFT; width = -width; }
            fmt++;
        } else {
            while (k_isdigit(*fmt)) width = width * 10 + (*fmt++ - '0');
        }

        enum { LEN_DEFAULT, LEN_HH, LEN_H, LEN_L, LEN_LL, LEN_Z } length = LEN_DEFAULT;
        if (*fmt == 'l') {
            fmt++;
            if (*fmt == 'l') { length = LEN_LL; fmt++; }
            else length = LEN_L;
        } else if (*fmt == 'h') {
            fmt++;
            if (*fmt == 'h') { length = LEN_HH; fmt++; }
            else length = LEN_H;
        } else if (*fmt == 'z') {
            length = LEN_Z;
            fmt++;
        }

        switch (*fmt) {
            case 'c': {
                char c = (char)va_arg(args, int);
                if (!(flags & FMT_LEFT)) count += kput_pad(out, ctx, ' ', width - 1);
                out(c, ctx);
                count++;
                if (flags & FMT_LEFT) count += kput_pad(out, ctx, ' ', width - 1);
                break;
            }
            case 's': {
                const char *s = va_arg(args, const char *);
                if (!s) s = "(null)";
                int len = (int)k_strlen(s);
                int pad = (width > len) ? (width - len) : 0;
                if (!(flags & FMT_LEFT)) count += kput_pad(out, ctx, ' ', pad);
                while (*s) { out(*s++, ctx); count++; }
                if (flags & FMT_LEFT) count += kput_pad(out, ctx, ' ', pad);
                break;
            }
            case 'd':
            case 'i': {
                int64_t val = 0;
                if (length == LEN_LL) val = va_arg(args, long long);
                else if (length == LEN_L) val = va_arg(args, long);
                else if (length == LEN_Z) val = va_arg(args, ptrdiff_t);
                else if (length == LEN_H) val = (short)va_arg(args, int);
                else if (length == LEN_HH) val = (signed char)va_arg(args, int);
                else val = va_arg(args, int);

                int is_neg = (val < 0);
                uint64_t uval = is_neg ? ((uint64_t)(-(val + 1)) + 1) : (uint64_t)val;
                count += kput_num(out, ctx, uval, 10, is_neg, width, flags);
                break;
            }
            case 'u':
            case 'x':
            case 'X':
            case 'o':
            case 'b': {
                if (*fmt == 'X') flags |= FMT_UPPER;
                int base = 10;
                if (*fmt == 'x' || *fmt == 'X') base = 16;
                else if (*fmt == 'o') base = 8;
                else if (*fmt == 'b') base = 2;

                uint64_t val = 0;
                if (length == LEN_LL) val = va_arg(args, unsigned long long);
                else if (length == LEN_L) val = va_arg(args, unsigned long);
                else if (length == LEN_Z) val = va_arg(args, size_t);
                else if (length == LEN_H) val = (unsigned short)va_arg(args, unsigned int);
                else if (length == LEN_HH) val = (unsigned char)va_arg(args, unsigned int);
                else val = va_arg(args, unsigned int);

                count += kput_num(out, ctx, val, base, 0, width, flags);
                break;
            }
            case 'p': {
                uintptr_t ptr = (uintptr_t)va_arg(args, void *);
                flags |= FMT_ALT;
                count += kput_num(out, ctx, (uint64_t)ptr, 16, 0, width, flags);
                break;
            }
            case '%':
                out('%', ctx);
                count++;
                break;
            case '\0':
                return count;
            default:
                out('%', ctx);
                out(*fmt, ctx);
                count += 2;
                break;
        }
        fmt++;
    }
    return count;
}
