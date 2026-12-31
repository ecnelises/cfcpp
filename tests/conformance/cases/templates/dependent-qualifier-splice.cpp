/* cf-test
purpose = "Qualify a local type by a reflection of a type parameter."
clauses = ["basic.splice", "temp.dep.type"]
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
template<class T> int test() {
  typename[:^^T:] ::type val = 42;
  return val;
}
int main() { return test<H>(); }
