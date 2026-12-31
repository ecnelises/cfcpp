/* cf-test
purpose = "Require typename when an indexed qualifier names a member alias template."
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
  T...[0] ::template Alias<int> val = 42; // cf-fail
  return val;
}
int main() { return test<H>(); }
