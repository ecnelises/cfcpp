/* cf-test
purpose = "Retain a pointer around a dependent decltype in an imported type argument expansion."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_declarator.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_declarator;
int main() { return test<int, short>(); }
