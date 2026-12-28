/* cf-test
purpose = "An explicit bound overrides an earlier default in a later array type."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "temp.param"]
units = ["units/semantic_projected_override.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_override;
int main() { return choose(0); }
