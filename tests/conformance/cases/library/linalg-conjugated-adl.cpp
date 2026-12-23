/* cf-test
purpose = "Find a hidden conjugation friend without converting unrelated values to arithmetic."
clauses = ["linalg.conj.conjugated", "linalg.helpers.conj"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
namespace my {
struct Number {
  long v;
  friend constexpr Number conj(Number x) { return {-x.v}; }
};
struct Real {
  int v;
  constexpr operator int() const { return v; }
};
} // namespace my
constexpr bool test() {
  my::Number x[] = {{1}, {2}, {3}};
  auto a = std::linalg::conjugated(std::mdspan(x));
  static_assert(std::is_same_v<typename decltype(a)::reference, my::Number>);
  my::Real y[] = {{42}};
  auto b = std::linalg::conjugated(std::mdspan(y));
  static_assert(
      std::is_same_v<decltype(b),
                     std::mdspan<my::Real, std::extents<std::size_t, 1>>>);
  return a[2].v == -3 && b[0].v == 42;
}
static_assert(test());
int main() { return test() ? 42 : 0; }
