/* cf-test
purpose = "Replace the scalar allocation and deallocation definitions."
clauses = ["new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int n = 0;
void *operator new(std::size_t size) {
  n += 10;
  if (void *p = std::malloc(size ? size : 1))
    return p;
  throw std::bad_alloc{};
}
void operator delete(void *ptr) noexcept {
  n += 32;
  std::free(ptr);
}
int main() {
  void *p = ::operator new(12);
  ::operator delete(p);
  return n;
}
