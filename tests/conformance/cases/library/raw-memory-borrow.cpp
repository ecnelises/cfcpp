/* cf-test
purpose = "Return dangling independently for each temporary owning range."
clauses = ["uninitialized.copy", "uninitialized.move", "specialized.destroy", "range.dangling"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <span>
#include <vector>
namespace r = std::ranges;
struct Range {
  int *p;
  int *begin() { return p; }
  int *end() { return p + 2; }
};
int main() {
  auto p = std::allocator<int>().allocate(2);
  auto a =
      r::uninitialized_copy(std::vector<int>{24, 18}, std::span<int>(p, 2));
  static_assert(std::is_same_v<decltype(a.in), r::dangling>);
  int n = p[0] + p[1];
  r::destroy(p, a.out);
  int x[] = {21, 21};
  auto b = r::uninitialized_move(x, Range{p});
  static_assert(std::is_same_v<decltype(b.out), r::dangling>);
  if (p[0] + p[1] != n || b.in != x + 2)
    return 1;
  r::destroy(Range{p});
  std::allocator<int>().deallocate(p, 2);
  return n;
}
