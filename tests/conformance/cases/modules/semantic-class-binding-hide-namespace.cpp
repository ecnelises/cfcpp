/* cf-test
purpose = "A later class member hides a namespace constant when the default argument is instantiated."
clauses = ["module.import", "dcl.fct.default", "class.member.lookup"]
units = ["units/semantic_class_binding_hide_namespace.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_hide_namespace;
int main() { return X<int>{}.f(); }
