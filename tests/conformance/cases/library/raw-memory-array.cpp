/* cf-test
purpose = "Construct and destroy a bounded array in typed storage."
clauses = ["expr.const", "specialized.construct", "specialized.destroy"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
constexpr int f() {
  using T = int[2];
  auto p = std::allocator<T>().allocate(2);
  auto q = std::construct_at(p);
  int r = (*q)[0] + (*q)[1];
  std::destroy_at(q);
  std::allocator<T>().deallocate(p, 2);
  return r + 42;
}
static_assert(f() == 42);
int main() { return f(); }
