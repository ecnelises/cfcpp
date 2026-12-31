/* cf-test
purpose = "Pass a defaulted aggregate declared by the interface partition."
clauses = ["module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/part_defaults_record_core.cppm","units/part_defaults_record.cppm"]
*/
import part_defaults_record;

int main() { return get(); }
