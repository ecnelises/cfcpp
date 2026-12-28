/* cf-test
purpose = "Keep an element qualifier in the argument to a size fold."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_const.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_const;
int main() { return test<int, short>(); }
