/* cf-test
purpose = "A class constant hides an outer module constant in an unqualified bound."
clauses = ["module.import", "dcl.array", "basic.lookup.unqual"]
units = ["units/semantic_class_binding_hidden_constant.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_hidden_constant;
int main() { return sizeof(X<int>) / sizeof(int) + 38; }
