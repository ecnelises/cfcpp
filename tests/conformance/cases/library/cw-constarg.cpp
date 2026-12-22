/* cf-test
purpose = "A constant function and constant arguments produce a wrapped result"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
constexpr int f(int x) { return x + 1; }
int main() { return std::cw<f>(std::cw<41>).value; }
