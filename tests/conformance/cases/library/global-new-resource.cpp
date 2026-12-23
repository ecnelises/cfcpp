/* cf-test
purpose = "Route the default memory resource through global allocation."
clauses = ["new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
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
int main() {
  auto r = std::pmr::new_delete_resource();
  auto p = r->allocate(8, 4);
  r->deallocate(p, 8, 4);
  return calls == 2 ? 42 : 1;
}
