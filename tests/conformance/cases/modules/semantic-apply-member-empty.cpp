/* cf-test
purpose = "No member type is needed when the type pack expands to no elements."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_member_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_member_empty;
int main() { return test<>(); }
