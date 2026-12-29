/* cf-test
purpose = "An imported constructor obtains its default argument from a later static member."
clauses = ["module.import", "dcl.fct.default", "class.ctor"]
units = ["units/semantic_class_binding_constructor.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_constructor;
int main() { return X<int>{}.v; }
