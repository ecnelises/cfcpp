#include <cstdlib>
#include <new>
int allocations;
void *operator new(std::size_t bytes) {
  ++allocations;
  if (void *p = std::malloc(bytes ? bytes : 1))
    return p;
  throw std::bad_alloc{};
}
void operator delete(void *ptr) noexcept {
  ++allocations;
  std::free(ptr);
}
