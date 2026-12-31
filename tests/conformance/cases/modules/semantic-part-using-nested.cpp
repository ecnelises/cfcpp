/* cf-test
purpose = "Introduce a partition function in another exported namespace."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_nested_0.cppm","units/semantic_part_using_nested.cppm"]
*/
import semantic_part_using_nested;

int main() { return M::f(40); }
