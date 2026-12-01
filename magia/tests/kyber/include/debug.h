#ifndef DEBUG_H
#define DEBUG_H

// `do { ... } while (0)` prevents attaching this to a trailing else statement.
#define ASSERT(condition, message) do { if (!(condition)) warning(__FILE__, __LINE__, (message)); } while (0)

void warning(const char *file, int line, const char *message);

#endif // DEBUG_H
