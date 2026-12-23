/* cf-test
purpose = "Route the default memory resource through global allocation."
clauses = ["new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
#include <cstddef>
#include <memory_resource>
int calls;
void *operator new(std::size_t n) {
  ++calls;
  if (void *p = std::malloc(n ? n : 1))
    return p;
  throw std::bad_alloc{};
}
void operator delete(void *p) noexcept {
  ++calls;
  std::free(p);
}
void *operator new(std::size_t n, std::align_val_t a) {
  if (static_cast<std::size_t>(a) > alignof(std::max_align_t))
    throw std::bad_alloc{};
  return ::operator new(n);
}
void operator delete(void *p, std::align_val_t) noexcept {
  ::operator delete(p);
}
int main() {
  auto r = std::pmr::new_delete_resource();
  auto p = r->allocate(8, 4);
  r->deallocate(p, 8, 4);
  return calls == 2 ? 42 : 1;
}
