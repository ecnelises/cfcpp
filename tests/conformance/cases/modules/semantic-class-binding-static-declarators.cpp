/* cf-test
purpose = "Successive static declarators use earlier names from the same declaration."
clauses = ["module.import", "dcl.array", "class.static.data"]
units = ["units/semantic_class_binding_static_declarators.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_static_declarators;
int main() { return sizeof(X<int>) / sizeof(int) + 36; }
