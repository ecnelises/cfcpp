/* cf-test
purpose = "Leave the initializer of a value fold when the concept receives no sizes."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_size_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_size_empty;
int main() { return test<>(); }
