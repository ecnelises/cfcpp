/* cf-test
purpose = "Preserve dependence through a local alias for an indexed element."
clauses = ["dcl.type.pack.index"]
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
  using U = T...[0];
  U::type val = 42; // cf-fail
  return val;
}
int main() { return test<H>(); }
