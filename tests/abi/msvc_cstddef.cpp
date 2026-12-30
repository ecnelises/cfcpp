#include <cstddef>
struct Pair {
  int x, y;
};
int select(int *) { return 1; }
int select(std::nullptr_t) { return 2; }
static_assert(offsetof(Pair, y) == 4);
static_assert(sizeof(std::size_t) == 8);
static_assert(sizeof(std::ptrdiff_t) == 8);
static_assert(alignof(std::max_align_t) >= alignof(double));
constexpr std::byte byte = std::byte{10} << 2;
static_assert(std::to_integer<int>(byte) == 40);
int main() {
  std::nullptr_t value = __nullptr;
  return std::to_integer<int>(byte) + select(value);
}
