/* cf-test
purpose = "A static member call supplies a constructor argument that is used in a member initializer."
clauses = ["module.import", "dcl.fct.default", "class.ctor"]
units = ["units/semantic_class_binding_constructor_call.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_constructor_call;
int main() { return X<int>{}.v; }
