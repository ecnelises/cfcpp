/* cf-test
purpose = "An expanded sequence can occur between two fixed arguments for the same pack."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_offset.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_offset;
int main() { return test<0, 1>(); }
