/* cf-test
purpose = "Name a member template through the second type of a pack."
clauses = ["dcl.type.pack.index", "temp.names"]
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
  typename T...[1] ::template Alias<int> val = 42;
  return val;
}
int main() { return test<int, H>(); }
