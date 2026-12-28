/* cf-test
purpose = "Use a bound class template and a separate bound type in the same imported size expression."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_mapped_template.cppm"]
mode = "run"
result = 42
*/
import semantic_mapped_template;
int main() { return choose(0); }
