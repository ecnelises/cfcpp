/* cf-test
purpose = "Use a spliced type qualifier in a cast."
clauses = ["basic.splice"]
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
template<class T> int test() { return static_cast<[:^^T:] ::type>(42); }
int main() { return test<H>(); }
