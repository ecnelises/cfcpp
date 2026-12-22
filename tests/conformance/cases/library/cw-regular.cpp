/* cf-test
purpose = "Runtime arguments use ordinary invocation"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
constexpr int f(int x) { return x + 1; }
int main() { return std::cw<f>(41); }
