/* cf-test
purpose = "An all-pack class template can qualify a type using its expanded pack."
clauses = ["module.import", "temp.local", "temp.variadic"]
units = ["units/semantic_class_scope_pack_type.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_pack_type;
int main() { return X<char, int>{}.f(); }
