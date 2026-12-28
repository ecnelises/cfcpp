/* cf-test
purpose = "Resolve a nested type in each expanded element before evaluating the constraint."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_member.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_member;
int main() { return test<Box<int>, Box<short>>(); }
