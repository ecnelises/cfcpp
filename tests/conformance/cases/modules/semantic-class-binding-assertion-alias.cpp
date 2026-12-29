/* cf-test
purpose = "A class alias qualifies a static assertion operand."
clauses = ["module.import", "temp.local", "dcl.pre"]
units = ["units/semantic_class_binding_assertion_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_assertion_alias;
int main() { return sizeof(X<int>) ? 42 : 1; }
