/* cf-test
purpose = "Obtain a type argument pack from array bounds supplied by a pack of constants."
clauses = ["module.import", "temp.variadic", "temp.constr.atomic"]
units = ["units/semantic_apply_extent.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_extent;
int main() { return test<1, 2>(); }
