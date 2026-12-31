/* cf-test
purpose = "Require typename for a dependent spliced qualifier in a local declaration."
clauses = ["basic.splice", "temp.res"]
mode = "diagnose"
code = "E.template.typename"
years = [26]
*/
#include <meta>
struct H {
  using type = int;
  template<class U> using Alias = U;
  static int f() { return 42; }
};
template<class T> int test() {
  [:^^T:] ::type val = 42; // cf-fail
  return val;
}
int main() { return test<H>(); }
