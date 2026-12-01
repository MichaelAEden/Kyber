#include "unit_test.h"

#include "utils/printf.h"

static void report_failure(const char *test, const char *file, const int line,
                           const char *assertion)
{
    printf("FAIL %s at %s:%d: %s", test, file, line, assertion);
}

void expect_true(const int condition, const char *test, const char *file, const int line,
                 const char *assertion)
{
    if (!condition) {
        report_failure(test, file, line, assertion);
        printf("\n");
    }
}

void expect_eq(const int32_t expected, const int32_t actual, const char *test, const char *file,
               const int line, const char *assertion)
{
    if (expected != actual) {
        report_failure(test, file, line, assertion);
        printf(" (expected %d, got %d)\n", (int)expected, (int)actual);
    }
}

void expect_array_eq(const uint16_t *expected, const uint16_t *actual, const size_t length,
                     const char *test, const char *file, const int line, const char *assertion)
{
    size_t first = 0;
    size_t mismatches = 0;
    for (size_t i = 0; i < length; i++) {
        if (expected[i] != actual[i]) {
            if (mismatches == 0) {
                first = i;
            }
            mismatches++;
        }
    }

    if (mismatches > 0) {
        report_failure(test, file, line, assertion);
        printf(" (%d of %d differ; first at index %d: expected %d, got %d)\n", (int)mismatches,
               (int)length, (int)first, (int)expected[first], (int)actual[first]);
    }
}
