/* cf-test
purpose = "An empty argument list can be evaluated as a constant call"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
constexpr int f() { return 42; }
int main() { return std::cw<f>().value; }
