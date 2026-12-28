/* cf-test
purpose = "Adjust an explicitly supplied function type in a by-value template parameter."
clauses = ["temp.deduct", "module.reach", "dcl.fct"]
units = ["units/semantic_parameter_function_type.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_function_type;
int add(int n) { return n + 20; }
int main() { return give<int(int)>(add); }
