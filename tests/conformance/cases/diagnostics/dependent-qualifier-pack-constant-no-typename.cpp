/* cf-test
purpose = "Require typename with a constant template parameter index."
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
template<int J, class... T> int test() {
  T...[J] ::type val = 42; // cf-fail
  return val;
}
int main() { return test<0, H>(); }
