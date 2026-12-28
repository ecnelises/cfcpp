/* cf-test
purpose = "A value default can be used both inside and outside a type query."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "temp.param"]
units = ["units/semantic_projected_offset.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_offset;
int main() { return choose(0); }
