/* cf-test
purpose = "Compute alignment of an array supplied by earlier defaults."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "temp.param"]
units = ["units/semantic_projected_alignment.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_alignment;
int main() { return choose(0); }
