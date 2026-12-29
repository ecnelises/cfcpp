/* cf-test
purpose = "A later parameter has no effect on lookup in an earlier default."
clauses = ["module.import", "dcl.fct.default", "basic.scope.param"]
units = ["units/semantic_class_binding_later_name.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_later_name;
int main() { return X<int>{}.f(); }
