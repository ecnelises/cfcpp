/* cf-test
purpose = "Start and end multiple lifetimes over the same allocation in a constant expression."
clauses = ["expr.const", "uninitialized.copy", "uninitialized.move", "uninitialized.fill", "uninitialized.construct.value", "specialized.destroy"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <memory>
constexpr int f() {
  int a[] = {9, 10, 2};
  std::allocator<int> alloc;
  int *p = alloc.allocate(6);
  auto q = std::uninitialized_copy(a, a + 3, p);
  auto r = std::uninitialized_move_n(p, 3, q);
  int x = p[3] + p[4] + p[5];
  if (r.first != q || r.second != p + 6)
    return 1;
  std::destroy(p, p + 6);
  std::uninitialized_value_construct_n(p, 3);
  std::uninitialized_fill(q, p + 6, 7);
  int n = p[0] + p[1] + p[2] + p[3] + p[4] + p[5] + x;
  std::destroy_n(p, 6);
  alloc.deallocate(p, 6);
  return n;
}
static_assert(f() == 42);
int main() { return f(); }
