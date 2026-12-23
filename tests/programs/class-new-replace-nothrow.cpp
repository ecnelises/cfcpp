#include <new>
#include <cstdlib>
int n;
void *operator new(std::size_t, const std::nothrow_t &) noexcept {
  ++n;
  return nullptr;
}
int main() {
  auto p = new (std::nothrow) int(4);
  return !p && n == 1 ? 42 : 1;
}
