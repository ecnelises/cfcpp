/* cf-test
purpose = "Array size depends on the substituted element type."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "temp.param"]
units = ["units/semantic_projected_element.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_element;
int main() { return choose(0); }
