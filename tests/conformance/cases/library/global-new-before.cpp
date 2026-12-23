/* cf-test
purpose = "Declare replacement functions before the header."
clauses = ["new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdlib>
int calls = 0;
void *operator new(std::size_t s) {
  ++calls;
  if (void *p = std::malloc(s ? s : 1))
    return p;
  std::abort();
}
void operator delete(void *p) noexcept {
  ++calls;
  std::free(p);
}
#include <new>
int main() {
  auto p = ::operator new(8);
  ::operator delete(p);
  return calls == 2 ? 42 : 1;
}
