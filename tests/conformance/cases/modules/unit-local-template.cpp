/* cf-test
purpose = "Separate static variable and function templates while retaining same-module template lookup."
clauses = ["module.import", "module.unit", "basic.link"]
mode = "run"
result = 42
units = ["units/local_templates.cppm", "units/local_template_impl.cppu"]
*/
import local_templates;
int main() { return inspect(); }
