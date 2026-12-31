/* cf-test
purpose = "Introduce a class template from a partition as a usable template name."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_templ_0.cppm","units/semantic_part_using_templ.cppm"]
*/
import semantic_part_using_templ;

int main() { return X<int>{42}.v; }
