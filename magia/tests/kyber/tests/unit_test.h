#ifndef UNIT_TEST_H
#define UNIT_TEST_H

#include <stddef.h>
#include <stdint.h>

#define EXPECT_TRUE(condition)                                  \
    expect_true((condition) != 0, __func__, __FILE__, __LINE__, \
                "EXPECT_TRUE(" #condition ")")

// Assert two integers are equal.
#define EXPECT_EQ(expected, actual)                               \
    expect_eq((expected), (actual), __func__, __FILE__, __LINE__, \
              "EXPECT_EQ(" #expected ", " #actual ")")

// Assert two uint16_t arrays have equal values in their first n elements.
// Reports first failure.
#define EXPECT_ARRAY_EQ(expected, actual, n)                                 \
    expect_array_eq((expected), (actual), (n), __func__, __FILE__, __LINE__, \
                    "EXPECT_ARRAY_EQ(" #expected ", " #actual ", " #n ")")

void expect_true(int condition, const char *test, const char *file, int line,
                 const char *assertion);
void expect_eq(int32_t expected, int32_t actual, const char *test, const char *file, int line,
               const char *assertion);
void expect_array_eq(const uint16_t *expected, const uint16_t *actual, size_t length,
                     const char *test, const char *file, int line, const char *assertion);

#endif // UNIT_TEST_H
