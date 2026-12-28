/* cf-test
purpose = "An expansion inside one class template-id contributes one concept argument."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_inner.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_inner;
int main() { return test<int, short>(); }
