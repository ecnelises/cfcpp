/* cf-test
purpose = "Retain an earlier default when the declaration omits the parameter names."
clauses = ["temp.deduct", "module.reach", "dcl.fct.default"]
units = ["units/semantic_parameter_unnamed.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_unnamed;
int main() { return give(40); }
