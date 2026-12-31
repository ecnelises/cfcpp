/* cf-test
purpose = "Supply an earlier parameter's default after a definition in a partition."
clauses = ["module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/part_defaults_after_core.cppm","units/part_defaults_after.cppm"]
*/
import part_defaults_after;

int main() { return sum(); }
