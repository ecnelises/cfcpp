/* cf-test
purpose = "Rebind the address of a module variable when another partition supplies an earlier default."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_default_ptr_0.cppm","units/semantic_part_default_ptr.cppm"]
*/
import semantic_part_default_ptr;

int main() { return plus(); }
