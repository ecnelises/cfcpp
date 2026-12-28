/* cf-test
purpose = "Bind a renamed dependent functional cast in a prior default argument."
clauses = ["temp.deduct", "module.reach", "dcl.fct.default"]
units = ["units/semantic_parameter_renamed.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_renamed;
int main() { return give(40); }
