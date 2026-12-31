/* cf-test
purpose = "Restore an implicit noexcept conversion in a default callback."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_fn_ptr_noexcept_0.cppm","units/semantic_part_fn_ptr_noexcept.cppm"]
*/
import semantic_part_fn_ptr_noexcept;

int main() { return call(); }
