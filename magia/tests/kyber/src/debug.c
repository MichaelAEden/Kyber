#include "debug.h"

#include "utils/printf.h"

void warning(const char *file, const int line, const char *message)
{
    printf("WARNING %s:%d: %s\n", file, line, message);
}
