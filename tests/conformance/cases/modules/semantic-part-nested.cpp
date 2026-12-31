/* cf-test
purpose = "Re-export a dotted interface partition with a namespace aggregate default."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_nested_0.cppm","units/semantic_part_nested_1.cppm","units/semantic_part_nested.cppm"]
*/
import semantic_part_nested.mod;
int main() { return total() + math::sum() - 42; }
