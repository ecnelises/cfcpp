/* cf-test
purpose = "A static assertion checks the actual specialization through its current template-id."
clauses = ["module.import", "class.static.data", "dcl.pre"]
units = ["units/semantic_class_binding_assertion.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_assertion;
int main() { return sizeof(X<int>) ? 42 : 0; }
