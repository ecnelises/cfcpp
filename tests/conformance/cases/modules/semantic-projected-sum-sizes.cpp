/* cf-test
purpose = "Sum sizes of the element and its defaulted array."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "temp.param"]
units = ["units/semantic_projected_sum_sizes.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_sum_sizes;
int main() { return choose(0); }
