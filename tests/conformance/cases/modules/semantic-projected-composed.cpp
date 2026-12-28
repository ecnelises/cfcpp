/* cf-test
purpose = "Reapply an array layer to a previous default before comparing constraints."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "temp.param"]
units = ["units/semantic_projected_composed.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_composed;
int main() { return choose(0); }
