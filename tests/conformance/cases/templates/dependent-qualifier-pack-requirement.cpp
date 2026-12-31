/* cf-test
purpose = "Check a requirement naming a nested type."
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
  static_assert(requires { typename T...[0] ::type; });
  return 42;
}
int main() { return test<H>(); }
