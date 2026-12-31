/* cf-test
purpose = "Use the partition's exported constant in a default expression."
clauses = ["module.import", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/part_defaults_constant_core.cppm","units/part_defaults_constant.cppm"]
*/
import part_defaults_constant;

int main() { return add(); }
