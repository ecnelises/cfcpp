/* cf-test
purpose = "Scale a vector through a read-only accessor whose offset policy retains its factor."
clauses = ["linalg.scaled.scaledaccessor", "linalg.scaled.scaled"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
constexpr bool check() {
  int raw[] = {2, 4, 6, 8};
  mdspan x(raw);
  auto y = scaled(1.5, x);
  static_assert(is_same_v<typename decltype(y)::element_type, const double>);
  static_assert(is_same_v<typename decltype(y)::reference, double>);
  auto part = submdspan(y, range_slice{1, 4, 2});
  if (y[1] != 6 || part[1] != 12 || part.accessor().scaling_factor() != 1.5)
    return false;
  auto back = conjugated(x);
  static_assert(is_same_v<decltype(back), decltype(x)>);
  back[0] = 28;
  return y[0] == 42;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
