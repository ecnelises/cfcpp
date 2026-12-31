/* cf-test
purpose = "Attach a new default only to the matching overload from a partition."
clauses = ["module.import", "dcl.fct.default", "over.match.viable"]
mode = "run"
result = 42
units = ["units/part_defaults_overload_core.cppm","units/part_defaults_overload.cppm"]
*/
import part_defaults_overload;

int main() { return get(); }
