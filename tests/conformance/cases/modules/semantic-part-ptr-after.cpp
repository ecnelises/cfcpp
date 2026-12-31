/* cf-test
purpose = "Attach a default pointer to a partition declaration from its primary interface."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_ptr_after_0.cppm","units/semantic_part_ptr_after.cppm"]
*/
import semantic_part_ptr_after;

int main() { return get(); }
