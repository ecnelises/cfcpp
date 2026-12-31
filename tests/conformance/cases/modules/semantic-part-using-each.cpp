/* cf-test
purpose = "Introduce a single scoped enumerator from an interface partition."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_each_0.cppm","units/semantic_part_using_each.cppm"]
*/
import semantic_part_using_each;

int main() { return int(x); }
