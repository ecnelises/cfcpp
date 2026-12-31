/* cf-test
purpose = "Rebind through an alias to an indexed pack element."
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
  using U = T...[0];
  typename U::template Alias<int> val = 42;
  return val;
}
int main() { return test<H>(); }
