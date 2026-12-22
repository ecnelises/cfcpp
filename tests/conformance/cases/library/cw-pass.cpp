/* cf-test
purpose = "A wrapper parameter with no known runtime value remains usable in a constant expression"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int foo(auto e) {
  static_assert(e == 42);
  return e;
}
int main() { return foo(std::cw<42>); }
