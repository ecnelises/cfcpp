#include <memory>
#include <cstdlib>
int count;
std::size_t bytes;
void *operator new(std::size_t n) {
  ++count;
  bytes = n;
  if (auto p = std::malloc(n ? n : 1))
    return p;
  throw std::bad_alloc{};
}
void operator delete(void *p) noexcept {
  ++count;
  std::free(p);
}
int main() {
  std::allocator<int> a;
  int *p = a.allocate(3);
  std::construct_at(p + 2, 40);
  int n = p[2];
  std::destroy_at(p + 2);
  a.deallocate(p, 3);
  return bytes >= sizeof(int) * 3 ? n + count : 1;
}
