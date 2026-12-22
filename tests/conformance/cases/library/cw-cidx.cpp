/* cf-test
purpose = "A constant index into a literal produces a wrapped character"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int main() { return std::cw<"AB*">[std::cw<2>].value; }
