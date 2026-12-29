/* cf-test
purpose = "A qualified dependent type alias is visible from an earlier method default."
clauses = ["module.import", "dcl.fct.default", "class.mem"]
units = ["units/semantic_class_binding_later_typename.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_later_typename;
int main() { return X<int>{}.f(); }
