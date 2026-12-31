/* cf-test
purpose = "Use a non-exported introduction in an exported function definition."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_inside_0.cppm","units/semantic_part_using_inside.cppm"]
*/
import semantic_part_using_inside;

int main() { return g(); }
