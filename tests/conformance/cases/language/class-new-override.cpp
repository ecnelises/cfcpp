/* cf-test
purpose = "Replace ordinary allocation and deallocation for a new-expression."
clauses = ["expr.new","expr.delete","new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int count;
void *operator new(std::size_t n) {
  ++count;
  if (auto p = std::malloc(n))
    return p;
  throw std::bad_alloc{};
}
void operator delete(void *p) noexcept {
  ++count;
  std::free(p);
}
int main() {
  auto p = new int(40);
  auto v = *p;
  delete p;
  // [expr.new] The implementation can elide a replaceable allocation.
  return v == 40 && (count == 2 || count == 0) ? 42 : 1;
}
