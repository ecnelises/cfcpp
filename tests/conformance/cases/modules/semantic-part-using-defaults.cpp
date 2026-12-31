/* cf-test
purpose = "A later reachable default remains attached to a function introduced from a partition."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_defaults_0.cppm","units/semantic_part_using_defaults.cppm"]
*/
import semantic_part_using_defaults;

int main() { return f(); }
