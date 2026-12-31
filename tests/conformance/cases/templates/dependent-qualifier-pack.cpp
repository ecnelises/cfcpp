/* cf-test
purpose = "Declare a local using the first type of a pack as a qualifier."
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
  typename T...[0] ::type val = 42;
  return val;
}
int main() { return test<H>(); }
