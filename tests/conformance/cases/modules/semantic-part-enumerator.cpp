/* cf-test
purpose = "Keep the scoped enumeration in the inherited default argument."
clauses = ["module.unit", "module.import", "dcl.enum", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_enumerator_0.cppm","units/semantic_part_enumerator.cppm"]
*/
import semantic_part_enumerator;

int main() { return add(); }
