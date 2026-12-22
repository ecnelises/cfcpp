/* cf-test
purpose = "A function designator is deduced as an invocable function pointer"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int f(int x) { return x; }
int main() { return std::cw<f>.value(42); }
