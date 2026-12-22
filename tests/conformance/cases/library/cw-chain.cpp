/* cf-test
purpose = "A local object returned from a generic function can supply a constant expression via conversion"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
constexpr auto foo(auto a, auto b) { return a + b; }
int main() {
  auto n = foo(std::cw<15>, std::cw<27>);
  static_assert(n == 42);
  return n;
}
