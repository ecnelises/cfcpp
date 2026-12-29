/* cf-test
purpose = "A current template-id containing a pack can select a static data member."
clauses = ["module.import", "temp.local", "temp.variadic"]
units = ["units/semantic_class_scope_pack_value.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_pack_value;
int main() { return X<char, int>{}.f(); }
