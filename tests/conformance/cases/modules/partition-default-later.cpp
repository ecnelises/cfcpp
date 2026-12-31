/* cf-test
purpose = "Supply the last default on a declaration after a partition definition."
clauses = ["module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/part_defaults_later_core.cppm","units/part_defaults_later.cppm"]
*/
import part_defaults_later;

int main() { return sum(40); }
