/* cf-test
purpose = "Propagate conversion constraints and values from the nested accessor."
clauses = ["linalg.scaled.scaledaccessor"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
constexpr bool check() {
  using A = scaled_accessor<int, default_accessor<int>>;
  using B = scaled_accessor<int, default_accessor<const int>>;
  static_assert(is_convertible_v<A, B> && !is_convertible_v<B, A>);
  int n = 21;
  A a(2, default_accessor<int>{});
  B b = a;
  return b.access(&n, 0) == 42;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
