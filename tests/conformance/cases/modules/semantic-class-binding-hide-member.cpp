/* cf-test
purpose = "An earlier parameter hides a static data member in a size query."
clauses = ["module.import", "dcl.fct.default", "basic.scope.param"]
units = ["units/semantic_class_binding_hide_member.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_hide_member;
int main() { return X<int>{}.f(1); }
