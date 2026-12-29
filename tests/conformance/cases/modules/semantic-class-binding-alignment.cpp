/* cf-test
purpose = "A qualified deduced constant controls the alignment of a member."
clauses = ["module.import", "class.static.data", "dcl.align"]
units = ["units/semantic_class_binding_alignment.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_alignment;
int main() { return alignof(X<int>) + 34; }
