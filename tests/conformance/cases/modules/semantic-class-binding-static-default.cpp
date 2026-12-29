/* cf-test
purpose = "A static method uses a later class constant in its default argument."
clauses = ["module.import", "dcl.fct.default", "class.static.data"]
units = ["units/semantic_class_binding_static_default.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_static_default;
int main() { return X<int>::f(); }
