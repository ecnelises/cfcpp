/* cf-test
purpose = "Use a constant template parameter as the index."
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
template<int J, class... T> int test() {
  typename T...[J] ::type val = 42;
  return val;
}
int main() { return test<0, H>(); }
