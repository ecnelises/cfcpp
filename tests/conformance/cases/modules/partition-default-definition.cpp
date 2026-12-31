/* cf-test
purpose = "Keep an earlier export when the primary defines the function without an export specifier."
clauses = ["module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/part_defaults_definition_core.cppm","units/part_defaults_definition.cppm"]
*/
import part_defaults_definition;

int main() { return use(); }
