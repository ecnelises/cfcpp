/* cf-test
purpose = "Use an enumerator as the index in a cast type."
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
enum { pick = 0 };
template<class... T> int test() { return static_cast<T...[pick] ::type>(42); }
int main() { return test<H>(); }
