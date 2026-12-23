/* cf-test
purpose = "Move-assign a wrapper of a non-assignable move-only class"
clauses = ["range.single.view","range.move.wrap"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
namespace r = std::ranges;
struct T {
  int n;
  T(int x) : n(x) {}
  T(T &&) = default;
  T(const T &) = delete;
  T &operator=(T &&) = delete;
};
int main() {
  r::single_view<T> x(std::in_place, 42), y(std::in_place, 1);
  y = std::move(x);
  return y.front().n;
}
