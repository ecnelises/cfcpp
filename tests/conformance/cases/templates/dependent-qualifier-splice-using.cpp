/* cf-test
purpose = "Name the spliced nested type in an alias declaration."
clauses = ["basic.splice", "temp.res"]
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
  using U2 = [:^^T:] ::type;
  U2 val = 42;
  return val;
}
int main() { return test<H>(); }
