/* cf-test
purpose = "Bind a non-exported helper in a partition's default argument."
clauses = ["module.import", "dcl.fct.default", "module.reach"]
mode = "run"
result = 42
units = ["units/part_defaults_hidden_core.cppm","units/part_defaults_hidden.cppm"]
*/
import part_defaults_hidden;

int main() { return sum(); }
