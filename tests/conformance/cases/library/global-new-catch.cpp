/* cf-test
purpose = "Turn an exception from a replacing allocation function into null."
clauses = ["new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
int calls;
void *operator new(std::size_t n) {
  ++calls;
  throw std::bad_alloc{};
}
int main() {
  auto p = ::operator new(3, std::nothrow);
  return !p && calls == 1 ? 42 : 1;
}
