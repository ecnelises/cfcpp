/* cf-test
purpose = "Local declarations in conditions, loops and structured bindings hide unrelated TU-local names."
clauses = ["basic.link", "module.interface", "basic.scope.block"]
units = ["units/exposure_control_shadow.cppm"]
mode = "run"
result = 42
*/
import exposure_control_shadow;
int main() { return value(20); }
