/* cf-test
purpose = "A pointer to a bound array still has pointer size."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "temp.param"]
units = ["units/semantic_projected_array_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_array_pointer;
int main() { return choose(0); }
