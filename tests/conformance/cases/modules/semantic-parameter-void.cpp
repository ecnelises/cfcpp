/* cf-test
purpose = "Treat a written void as an empty function parameter list in a template image."
clauses = ["temp.deduct", "module.reach", "dcl.fct"]
units = ["units/semantic_parameter_void.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_void;
int main() { return give(); }
