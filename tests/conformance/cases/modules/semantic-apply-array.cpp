/* cf-test
purpose = "Preserve the size of an array element pattern when expanding into a concept-id."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_array.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_array;
int main() { return test<int, short>(); }
