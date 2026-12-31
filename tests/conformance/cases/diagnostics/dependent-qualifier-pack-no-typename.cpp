/* cf-test
purpose = "Require typename before an indexed pack qualifier in a local declaration."
clauses = ["dcl.type.pack.index", "temp.res"]
mode = "diagnose"
code = "E.template.typename"
years = [26]
*/
struct H {
  using type = int;
  template<class U> using Alias = U;
  static int f() { return 42; }
};
template<class... T> int test() {
  T...[0] ::type val = 42; // cf-fail
  return val;
}
int main() { return test<H>(); }
