#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <kernel/format.h>
/* --- Bounds-Checked String Wrapper (ksnprintf) --- */
struct snprint_ctx {
    char *buf;
    size_t size;
    size_t pos;
};

static void buffer_out(char c, void *ctx) {
    struct snprint_ctx *s = (struct snprint_ctx *)ctx;
    /* Reserve 1 byte for the trailing '\0' */
    if (s->size > 0 && s->pos < s->size - 1) {
        s->buf[s->pos] = c;
    }
    s->pos++;
}

int kvsnprintf(char *buf, size_t size, const char *fmt, va_list args) {
    struct snprint_ctx ctx = { .buf = buf, .size = size, .pos = 0 };
    int ret = kvformat(buffer_out, &ctx, fmt, args);

    /* Always null-terminate if size > 0 */
    if (size > 0) {
        size_t term_idx = (ctx.pos < size - 1) ? ctx.pos : (size - 1);
        buf[term_idx] = '\0';
    }
    return ret;
}

int ksnprintf(char *buf, size_t size, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    int ret = kvsnprintf(buf, size, fmt, args);
    va_end(args);
    return ret;
}
