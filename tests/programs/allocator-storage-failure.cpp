#include <memory>
#include <cstdlib>
int n;
void *operator new(std::size_t) {
  ++n;
  throw std::bad_alloc{};
}
int main() {
  std::allocator<int> a;
  try {
    auto p = a.allocate(1);
    a.deallocate(p, 1);
  } catch (std::bad_alloc const &) {
    return n == 1 ? 42 : 1;
  }
  return 2;
}
