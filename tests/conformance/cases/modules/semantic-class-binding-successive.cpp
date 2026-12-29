/* cf-test
purpose = "A second default can inspect the parameter whose own default uses a later class member."
clauses = ["module.import", "dcl.fct.default", "basic.scope.param"]
units = ["units/semantic_class_binding_successive.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_successive;
int main() { return X<int>{}.f(); }
