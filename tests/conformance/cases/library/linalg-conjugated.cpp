/* cf-test
purpose = "Cancel two conjugations and slice a scaled conjugate view."
clauses = ["linalg.conj.conjugated", "linalg.conj.conjugatedaccessor", "linalg.scaled.scaled"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <complex>
#include <linalg>
using namespace std;
using namespace std::linalg;
constexpr bool check() {
  using C = complex<double>;
  C raw[] = {{1, 2}, {3, 4}, {5, 6}};
  mdspan a(raw);
  auto b = conjugated(a);
  static_assert(is_same_v<typename decltype(b)::element_type, const C>);
  if (b[0] != C(1, -2))
    return false;
  auto c = conjugated(b);
  static_assert(is_same_v<decltype(c), decltype(a)>);
  c[1] = C(8, 9);
  auto d = scaled(2.0, b);
  auto slice = submdspan(d, range_slice{1, 3});
  return b[1] == C(8, -9) && slice[0] == C(16, -18) && slice[1] == C(10, -12);
}
static_assert(check());
int main() { return check() ? 42 : 0; }
