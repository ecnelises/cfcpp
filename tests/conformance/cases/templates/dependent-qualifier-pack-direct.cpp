/* cf-test
purpose = "Direct-initialize a dependent object at an index converted to int."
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
  typename T...[int(false)] ::type val(42);
  return val;
}
int main() { return test<H>(); }
