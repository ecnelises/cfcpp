/* cf-test
purpose = "Deduce concept arguments from a decltype expansion with a dependent cast."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_decltype.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_decltype;
int main() { return test<int, short>(); }
