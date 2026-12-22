/* cf-test
purpose = "Own the elements of a string literal without retaining its address"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int main() { return std::cw<"*">.value[0]; }
