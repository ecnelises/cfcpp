/* cf-test
purpose = "Substitute a constant pack element in the qualifier of each fold operand."
clauses = ["module.reach", "temp.dep", "temp.inst", "temp.variadic"]
units = ["units/semantic_qualified_value.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_value;
int main() { return sum<13, 12, 17>(); }
