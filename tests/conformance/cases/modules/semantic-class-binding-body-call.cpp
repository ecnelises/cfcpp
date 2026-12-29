/* cf-test
purpose = "A method body can use a qualified call to a later static method."
clauses = ["module.import", "class.static.mfct", "basic.lookup.qual"]
units = ["units/semantic_class_binding_body_call.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_body_call;
int main() { return X<int>{}.f(); }
