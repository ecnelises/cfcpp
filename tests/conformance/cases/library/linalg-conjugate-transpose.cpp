/* cf-test
purpose = "Preserve a dynamic pitch across two complex conjugate transposes."
clauses = ["linalg.conjtransposed", "linalg.transp.transposed"]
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
  C data[24]{};
  using E = extents<int, 2, 3>;
  layout_left_padded<>::mapping<E> p(E{}, 7);
  mdspan m(data, p);
  m[1, 2] = C(3, 4);
  auto t = conjugate_transposed(m);
  if (t[2, 1] != C(3, -4) || t.stride(0) != 7)
    return false;
  auto x = conjugate_transposed(t);
  static_assert(is_same_v<decltype(m), decltype(x)>);
  x[1, 1] = C(42, 0);
  return data[8] == C(42, 0);
}
static_assert(check());
int main() { return check() ? 42 : 0; }
