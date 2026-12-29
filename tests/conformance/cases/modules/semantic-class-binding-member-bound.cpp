/* cf-test
purpose = "A field has one element per byte in the class template argument."
clauses = ["module.import", "dcl.array", "class.static.data"]
units = ["units/semantic_class_binding_member_bound.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_member_bound;
int main() { return sizeof(X<int>) / sizeof(int) + 38; }
