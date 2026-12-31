/* cf-test
purpose = "Require typename before a member template qualified by a splice."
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
  [:^^T:] ::template Alias<int> val = 42; // cf-fail
  return val;
}
int main() { return test<H>(); }
