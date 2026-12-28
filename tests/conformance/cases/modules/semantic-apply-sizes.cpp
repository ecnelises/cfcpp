/* cf-test
purpose = "Pass a pack of computed sizes to the imported concept's value fold."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_sizes.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_sizes;
int main() { return test<int, short>(); }
