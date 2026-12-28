/* cf-test
purpose = "Retain the folded arguments of a value pack in a constexpr constructor initializer."
clauses = ["module.interface", "over.match", "temp.over", "class.base.init"]
units = ["units/semantic_selected_ctor_pack.cppm"]
mode = "run"
result = 42
*/
import semantic_selected_ctor_pack;
int main() { return A{39}.x; }
