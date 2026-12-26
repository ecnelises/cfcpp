#include <string.h>

using Transfer = void *(*)(void *, const void *, size_t) noexcept;
Transfer other_copy() { return &::memcpy; }
Transfer other_move() { return &::memmove; }
