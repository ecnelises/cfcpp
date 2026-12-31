/* cf-test
purpose = "Introduce a variable template from a partition."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_var_template_0.cppm","units/semantic_part_using_var_template.cppm"]
*/
import semantic_part_using_var_template;

int main() { return x<int>; }
