/* cf-test
purpose = "Access to a private member used by an imported default is checked where the default was declared."
clauses = ["module.import", "dcl.fct.default", "class.access"]
units = ["units/semantic_class_binding_private_default.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_private_default;
int main() { return X<int>{}.f(); }
