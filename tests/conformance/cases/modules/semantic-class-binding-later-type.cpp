/* cf-test
purpose = "A member alias declared later supplies the type for an unqualified size query."
clauses = ["module.import", "dcl.fct.default", "class.mem"]
units = ["units/semantic_class_binding_later_type.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_later_type;
int main() { return X<int>{}.f(); }
