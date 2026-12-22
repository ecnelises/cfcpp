/* cf-test
purpose = "Negation of a constant boolean returns a wrapped result"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int main() { return (!std::cw<false>).value ? 42 : 1; }
