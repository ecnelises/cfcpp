/* cf-test
purpose = "Replace a non-assignable element during constant evaluation"
clauses = ["range.single.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
struct T {
  int n;
  constexpr T(int v) : n(v) {}
  constexpr T(const T &) = default;
  T &operator=(const T &) = delete;
};
constexpr int test() {
  r::single_view<T> a(std::in_place, 42), b(std::in_place, 1);
  b = a;
  return b.front().n;
}
static_assert(test() == 42);
int main() { return test(); }
