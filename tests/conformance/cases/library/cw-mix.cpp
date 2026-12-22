/* cf-test
purpose = "A mixed operand uses the ordinary integer operation"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int main() { return std::cw<40> + 2; }
