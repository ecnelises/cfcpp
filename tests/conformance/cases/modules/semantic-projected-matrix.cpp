/* cf-test
purpose = "Retain both dimensions of a defaulted array type."
clauses = ["module.import", "temp.constr.atomic", "temp.dep.constexpr", "temp.param"]
units = ["units/semantic_projected_matrix.cppm"]
mode = "run"
result = 42
*/
import semantic_projected_matrix;
int main() { return choose(0); }
