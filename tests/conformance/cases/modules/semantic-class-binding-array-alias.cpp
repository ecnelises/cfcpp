/* cf-test
purpose = "A qualified bound in an alias uses the current specialization."
clauses = ["module.import", "dcl.typedef", "dcl.array"]
units = ["units/semantic_class_binding_array_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_array_alias;
int main() { return sizeof(X<int>) / sizeof(int) + 38; }
