/* cf-test
purpose = "Combine defaults supplied in a partition and the defining primary interface."
clauses = ["module.import", "dcl.fct.default", "module.unit", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/part_defaults_merge_core.cppm","units/part_defaults_merge.cppm"]
*/
import part_defaults_merge;

int main() { return sum(); }
