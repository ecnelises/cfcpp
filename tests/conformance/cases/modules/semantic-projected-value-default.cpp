/* cf-test
purpose = "Use a bound array size as the default of another concept parameter."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "temp.param"]
units = ["units/semantic_projected_value_default.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_value_default;
int main() { return choose(0); }
