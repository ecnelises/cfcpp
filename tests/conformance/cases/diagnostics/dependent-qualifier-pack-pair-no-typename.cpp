/* cf-test
purpose = "Diagnose the unmarked dependent type of the second element."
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
  T...[1] ::type val = 42; // cf-fail
  return val;
}
int main() { return test<int, H>(); }
