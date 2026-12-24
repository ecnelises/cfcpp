/* cf-test
purpose = "Default the filled type from the element type for braced arguments."
clauses = ["uninitialized.fill", "expr.const"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <memory>
#include <span>
struct Pair {
  int x, y;
};
constexpr int f() {
  auto p = std::allocator<Pair>{}.allocate(3);
  std::uninitialized_fill_n(p, 1, {4, 6});
  std::ranges::uninitialized_fill(std::span<Pair>(p + 1, 1), {8, 10});
  std::ranges::uninitialized_fill_n(p + 2, 1, {12, 2});
  int sum = 0;
  for (int i = 0; i < 3; ++i)
    sum += p[i].x + p[i].y;
  std::ranges::destroy(p, p + 3);
  std::allocator<Pair>{}.deallocate(p, 3);
  return sum;
}
static_assert(f() == 42);
int main() { return f(); }
