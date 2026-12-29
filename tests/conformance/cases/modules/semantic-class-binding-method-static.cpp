/* cf-test
purpose = "A default argument on a method template can read a later static member."
clauses = ["module.import", "dcl.fct.default", "class.static.data"]
units = ["units/semantic_class_binding_method_static.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_method_static;
int main() { return X<int>{}.f(1); }
