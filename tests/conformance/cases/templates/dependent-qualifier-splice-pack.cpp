/* cf-test
purpose = "Qualify a local type with a spliced pack element."
clauses = ["basic.splice", "dcl.type.pack.index"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
struct H {
  using type = int;
  template<class U> using Alias = U;
  static int f() { return 42; }
};
template<class... T> int test() {
  typename[:^^T...[0]:] ::type val = 42;
  return val;
}
int main() { return test<H>(); }
