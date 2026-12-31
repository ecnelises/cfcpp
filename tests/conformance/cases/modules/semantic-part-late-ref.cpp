/* cf-test
purpose = "Add a reference default on a later declaration of a partition function."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_late_ref_0.cppm","units/semantic_part_late_ref.cppm"]
*/
import semantic_part_late_ref;

int main() { return next(); }
