/* cf-test
purpose = "Preserve the address of a noninitial subobject in a default argument."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_ptr_to_field_0.cppm","units/semantic_part_ptr_to_field.cppm"]
*/
import semantic_part_ptr_to_field;

int main() { return read(); }
