/* cf-test
purpose = "Name a nested type in a local alias without typename."
clauses = ["dcl.type.pack.index", "temp.res"]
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
  using U2 = T...[0] ::type;
  U2 val = 42;
  return val;
}
int main() { return test<H>(); }
