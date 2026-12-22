/* cf-test
purpose = "A potentially evaluated non-constexpr function falls back to an ordinary result"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int f(int x) { return x + 1; }
int main() { return std::cw<f>(std::cw<41>); }
