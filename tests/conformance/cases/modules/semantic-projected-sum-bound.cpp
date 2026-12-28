/* cf-test
purpose = "Evaluate a defaulted array bound containing an addition."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "temp.param"]
units = ["units/semantic_projected_sum_bound.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_sum_bound;
int main() { return choose(0); }
