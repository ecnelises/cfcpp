/* cf-test
purpose = "A captureless closure is a valid wrapped callable"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
constexpr auto f = [](int i) { return 6 * i; };
int main() { return std::cw<f>(std::cw<7>).value; }
