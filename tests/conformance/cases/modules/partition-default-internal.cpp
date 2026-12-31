/* cf-test
purpose = "Call the function in its defining module and from an independent importer."
clauses = ["module.import", "dcl.fct.default", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/part_defaults_internal_core.cppm","units/part_defaults_internal.cppm"]
*/
import part_defaults_internal;

int main() { return use() + read() - 42; }
