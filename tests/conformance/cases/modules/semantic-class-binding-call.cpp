/* cf-test
purpose = "A default argument calls a static member declared after the method."
clauses = ["module.import", "class.static.mfct", "dcl.fct.default"]
units = ["units/semantic_class_binding_call.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_call;
int main() { return X<int>{}.f(); }
