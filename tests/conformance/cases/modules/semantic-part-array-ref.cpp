/* cf-test
purpose = "Bind a default pointer to a particular element of a module array."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_array_ref_0.cppm","units/semantic_part_array_ref.cppm"]
*/
import semantic_part_array_ref;

int main() { return get(); }
