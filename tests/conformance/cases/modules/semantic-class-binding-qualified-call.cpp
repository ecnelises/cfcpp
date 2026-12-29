/* cf-test
purpose = "The injected name qualifies a call from a default argument."
clauses = ["module.import", "class.static.mfct", "dcl.fct.default"]
units = ["units/semantic_class_binding_qualified_call.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_qualified_call;
int main() { return X<int>{}.f(); }
