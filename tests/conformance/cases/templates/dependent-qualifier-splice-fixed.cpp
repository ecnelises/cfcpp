/* cf-test
purpose = "Resolve a fixed type splice without typename."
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
  [:^^H:] ::type val = 42;
  return val;
}
int main() { return test<H>(); }
