/* cf-test
purpose = "A free function template can use the length of an empty function parameter pack."
clauses = ["module.import", "dcl.fct.default", "temp.variadic"]
units = ["units/semantic_class_binding_free_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_free_empty;
int main() { return f(); }
