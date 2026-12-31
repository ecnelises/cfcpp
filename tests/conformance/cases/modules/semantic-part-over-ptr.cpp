/* cf-test
purpose = "Keep the selected overload of a function whose address supplies a default argument."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_over_ptr_0.cppm","units/semantic_part_over_ptr.cppm"]
*/
import semantic_part_over_ptr;

int main() { return call(); }
