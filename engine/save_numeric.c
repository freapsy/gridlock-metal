#include <math.h>
#include <stdlib.h>

// Same conversion and locale as SaveIn::next. Blood supplies one terminated token.
double savepilot_token_double(const char *token) {
    char *end;
    double v = strtod(token, &end);
    return end != token && *end == '\0' ? v : NAN;
}
