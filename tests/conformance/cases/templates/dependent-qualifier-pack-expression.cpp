/* cf-test
purpose = "Use a dependent index in a qualified local declaration."
clauses = ["dcl.type.pack.index"]
mode = "run"
result = 42
years = [26]
*/
struct H {
  using type = int;
  template<class U> using Alias = U;
  static int f() { return 42; }
};
template<class... T> int test() {
  typename T...[sizeof...(T) - 1] ::type val = 42;
  return val;
}
int main() { return test<H>(); }
