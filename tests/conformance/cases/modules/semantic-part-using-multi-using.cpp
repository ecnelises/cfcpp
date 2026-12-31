/* cf-test
purpose = "Combine a repeated and subsequently exported introduction of the same function."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_multi_using_0.cppm","units/semantic_part_using_multi_using.cppm"]
*/
import semantic_part_using_multi_using;

int main() { return f(40); }
