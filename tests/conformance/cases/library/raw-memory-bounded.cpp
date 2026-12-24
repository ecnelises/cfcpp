/* cf-test
purpose = "Stop at the shorter range and return both positions during constant evaluation."
clauses = ["expr.const", "uninitialized.copy", "uninitialized.move", "specialized.destroy"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <memory>
#include <ranges>
namespace r = std::ranges;
constexpr int f() {
  std::allocator<int> alloc;
  int *p = alloc.allocate(7);
  int a[] = {13, 3, 5, 8};
  auto t = r::uninitialized_copy(a, std::ranges::subrange(p, p + 3));
  auto m = r::uninitialized_move_n(p, 3, t.out, p + 6);
  if (t.in != a + 3 || m.in != p + 3 || m.out != p + 6)
    return 1;
  auto q = r::uninitialized_value_construct_n(m.out, 1);
  int n = p[0] + p[1] + p[2] + p[3] + p[4] + p[5] + p[6];
  if (r::destroy_n(p, 7) != q)
    return 2;
  alloc.deallocate(p, 7);
  return n;
}
static_assert(f() == 42);
int main() { return f(); }
