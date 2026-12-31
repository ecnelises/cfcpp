/* cf-test
purpose = "Preserve dependence when the index uses the pack length."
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
  T...[sizeof...(T) - 1] ::type val = 42; // cf-fail
  return val;
}
int main() { return test<H>(); }
