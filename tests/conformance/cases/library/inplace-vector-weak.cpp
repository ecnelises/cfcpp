/* cf-test
purpose = "Use synthesized weak ordering for an element type with less only."
clauses = ["inplace.vector.overview"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
struct X {
  int a;
  friend constexpr bool operator<(X x, X y) { return x.a < y.a; }
};
int main() {
  std::inplace_vector<X, 2> a, b;
  a.push_back(X{1});
  b.push_back(X{2});
  auto r = a <=> b;
  static_assert(std::is_same_v<decltype(r), std::weak_ordering>);
  return r < 0 ? 42 : 1;
}
