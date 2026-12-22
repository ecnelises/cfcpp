/* cf-test
purpose = "Multiple wrapped arguments are unwrapped for constant invocation"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
constexpr int add(int x, int y) { return x + y; }
int main() { return std::cw<add>(std::cw<40>, std::cw<2>).value; }
