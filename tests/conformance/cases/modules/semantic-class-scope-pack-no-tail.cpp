/* cf-test
purpose = "An empty pack leaves the non-pack prefix in its original position."
clauses = ["module.import", "temp.local", "temp.variadic"]
units = ["units/semantic_class_scope_pack_no_tail.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_pack_no_tail;
int main() { return X<int>{}.f(); }
