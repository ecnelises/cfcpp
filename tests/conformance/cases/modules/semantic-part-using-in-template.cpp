/* cf-test
purpose = "Keep ordinary lookup through a using-declaration when instantiating an exported wrapper."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_in_template_0.cppm","units/semantic_part_using_in_template.cppm"]
*/
import semantic_part_using_in_template;

int main() { return foo(40); }
