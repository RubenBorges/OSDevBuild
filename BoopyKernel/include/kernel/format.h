#pragma once
#include <stdarg.h>

typedef void (*kout_fn)(char c, void *ctx);
int kvformat(kout_fn out, void *ctx, const char *fmt, va_list args);
