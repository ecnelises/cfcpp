/* cf-test
purpose = "The global class template-id qualifies a static call in a default argument."
clauses = ["module.import", "class.static.mfct", "dcl.fct.default"]
units = ["units/semantic_class_binding_global_call.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_global_call;
int main() { return X<int>{}.f(); }
