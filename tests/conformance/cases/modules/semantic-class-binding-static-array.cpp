/* cf-test
purpose = "An imported constexpr array uses a member constant for its extent."
clauses = ["module.import", "dcl.array", "class.static.data"]
units = ["units/semantic_class_binding_static_array.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_static_array;
int main() { return sizeof(X<int>::a) / sizeof(int) + 38; }
