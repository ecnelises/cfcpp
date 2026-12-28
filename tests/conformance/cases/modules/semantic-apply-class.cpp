/* cf-test
purpose = "Form a distinct class template-id for each pack element in a concept."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_class.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_class;
int main() { return test<int, short>(); }
