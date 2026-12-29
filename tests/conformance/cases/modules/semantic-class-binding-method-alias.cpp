/* cf-test
purpose = "The sizes of a later class alias and a method parameter are computed independently."
clauses = ["module.import", "dcl.fct.default", "expr.sizeof"]
units = ["units/semantic_class_binding_method_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_method_alias;
int main() { return X<int>::f('A'); }
