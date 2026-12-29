/* cf-test
purpose = "A qualified constant from a class alias determines the extent of a later array alias."
clauses = ["module.import", "temp.local", "dcl.array"]
units = ["units/semantic_class_binding_bound_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_bound_alias;
int main() { return X<int>{}.f(); }
