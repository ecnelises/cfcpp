/* cf-test
purpose = "Remap the type in an inherited sizeof default after renaming template parameters."
clauses = ["temp.deduct", "module.reach", "dcl.fct.default"]
units = ["units/semantic_parameter_default_type.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_default_type;
int main() { return give(38); }
