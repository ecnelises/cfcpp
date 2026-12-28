/* cf-test
purpose = "The expansion supplies arguments to the pack after one fixed type parameter."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_prefix.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_prefix;
int main() { return test<int, short>(); }
