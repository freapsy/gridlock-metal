#include <stdint.h>
#include <stdio.h>

// Only the host libc formatting step. No caller-supplied format string.
int32_t savepilot_decimal(double q, int32_t mode, uint8_t *dst, size_t cap) {
    const char *fmt = mode == 0 ? "%.0f" : mode == 6 ? "%.6g" : "%.7g";
    return snprintf((char *)dst, cap, fmt, q);
}
