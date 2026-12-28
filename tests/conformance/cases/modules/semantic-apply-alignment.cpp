/* cf-test
purpose = "Expand an alignment query into an imported constant parameter pack."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_alignment.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_alignment;
int main() { return test<int, short>(); }
