#include <stacktrace>
std::stacktrace middle(std::stacktrace (*f)()) { return f(); }
