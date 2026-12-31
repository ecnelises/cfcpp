/* cf-test
purpose = "Bind a function introduced from a partition inside a default argument."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_in_default_0.cppm","units/semantic_part_using_in_default.cppm"]
*/
import semantic_part_using_in_default;

int main() { return foo(); }
