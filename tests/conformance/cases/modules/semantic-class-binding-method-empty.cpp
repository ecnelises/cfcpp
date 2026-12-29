/* cf-test
purpose = "The default following an empty function parameter pack still has its own slot."
clauses = ["module.import", "dcl.fct.default", "temp.variadic"]
units = ["units/semantic_class_binding_method_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_method_empty;
int main() { return X<int>{}.f(); }
