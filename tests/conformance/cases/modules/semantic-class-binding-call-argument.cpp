/* cf-test
purpose = "An imported method default forwards an explicit argument to a static helper."
clauses = ["module.import", "class.static.mfct", "dcl.fct.default"]
units = ["units/semantic_class_binding_call_argument.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_call_argument;
int main() { return X<int>{}.f(); }
