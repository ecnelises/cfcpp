/* cf-test
purpose = "Check a nested type requirement through a splice."
clauses = ["basic.splice"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
struct H {
  using type = int;
  template<class U> using Alias = U;
  static int f() { return 42; }
};
template<class T> int test() {
  static_assert(requires { typename[:^^T:] ::type; });
  return 42;
}
int main() { return test<H>(); }
