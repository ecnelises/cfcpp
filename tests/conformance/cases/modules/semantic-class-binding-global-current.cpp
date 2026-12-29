/* cf-test
purpose = "An absolute current template-id reaches a later static constant."
clauses = ["module.import", "dcl.fct.default", "temp.local"]
units = ["units/semantic_class_binding_global_current.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_global_current;
int main() { return X<int>{}.f(); }
