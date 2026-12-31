/* cf-test
purpose = "Name a member template through a spliced dependent alias."
clauses = ["basic.splice", "temp.names"]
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
  using U = T;
  typename[:^^U:] ::template Alias<int> val = 42;
  return val;
}
int main() { return test<H>(); }
