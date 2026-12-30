/* cf-test
purpose = "Integer operands yield less, greater or equal."
clauses = ["expr.spaceship"]
mode = "run"
result = 42
*/
#include <compare>
int main() { return (1 <=> 2) < 0 && (3 <=> 2) > 0 && (1 <=> 1) == 0 ? 42 : 1; }
