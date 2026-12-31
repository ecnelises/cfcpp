/* cf-test
purpose = "Preserve dependence through a splice reflecting an indexed element."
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
template<class... T> int test() {
  [:^^T...[0]:] ::type val = 42; // cf-fail
  return val;
}
int main() { return test<H>(); }
