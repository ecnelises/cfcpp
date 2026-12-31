/* cf-test
purpose = "Preserve dependence through an alias used in a splice."
clauses = ["basic.splice"]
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
  using U = T;
  [:^^U:] ::type val = 42; // cf-fail
  return val;
}
int main() { return test<H>(); }
