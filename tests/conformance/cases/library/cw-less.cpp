/* cf-test
purpose = "The relational operators preserve the boolean constant value"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int main() { return (std::cw<2> <= std::cw<6>).value ? 42 : 1; }
