/* cf-test
purpose = "A parameter is already in scope in its own unevaluated default argument."
clauses = ["module.import", "dcl.fct.default", "basic.scope.pdecl"]
units = ["units/semantic_class_binding_own.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_own;
int main() { return X<int>{}.f(); }
