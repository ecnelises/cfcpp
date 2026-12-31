/* cf-test
purpose = "Adjust the referent of a default to a noninitial base subobject."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/semantic_part_nonzero_base_0.cppm","units/semantic_part_nonzero_base.cppm"]
*/
import semantic_part_nonzero_base;

int main() { return get(); }
