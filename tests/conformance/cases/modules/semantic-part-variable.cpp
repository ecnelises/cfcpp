/* cf-test
purpose = "Use a re-exported scoped enumerator as a primary interface argument."
clauses = ["module.unit", "module.import", "dcl.enum"]
mode = "run"
result = 42
units = ["units/semantic_part_variable_0.cppm","units/semantic_part_variable.cppm"]
*/
import semantic_part_variable;

int main() { return get(Flag::On); }
