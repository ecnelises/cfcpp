/* cf-test
purpose = "Keep sizeof of a dependent static data member as an expression query."
clauses = ["module.interface", "module.import", "expr.sizeof"]
units = ["units/semantic_type_value.cppm"]
mode = "run"
result = 42
*/
import semantic_type_value;
struct Cell { static constexpr int value = 1; };
struct Empty {};
static_assert(HasValue<Cell> && !HasValue<Empty>);
int main() { return size<Cell>() + 38; }
