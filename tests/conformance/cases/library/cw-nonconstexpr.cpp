/* cf-test
purpose = "A nullary function need not be a constant expression"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int f() { return 42; }
int main() { return std::cw<f>(); }
