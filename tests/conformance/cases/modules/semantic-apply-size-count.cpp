/* cf-test
purpose = "Each expansion can also use the count of the complete pack."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_size_count.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_size_count;
int main() { return test<int, short>(); }
