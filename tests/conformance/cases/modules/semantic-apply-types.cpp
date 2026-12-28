/* cf-test
purpose = "Expand a type pack directly in an imported concept-id."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_types.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_types;
int main() { return test<int, short>(); }
