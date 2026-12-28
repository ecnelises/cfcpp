/* cf-test
purpose = "A nested requirement can apply a concept to an expanded type list."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_nested_requirement.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_nested_requirement;
int main() { return test<int, short>(); }
