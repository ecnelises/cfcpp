/* cf-test
purpose = "A different constexpr parameter type can supply one operand"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int main() { return (std::cw<40> + std::integral_constant<int, 2>{}).value; }
