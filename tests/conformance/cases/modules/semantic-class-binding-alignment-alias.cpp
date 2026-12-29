/* cf-test
purpose = "A class alias qualifies the required alignment of a field."
clauses = ["module.import", "temp.local", "dcl.align"]
units = ["units/semantic_class_binding_alignment_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_alignment_alias;
int main() { return alignof(X<int>) + 34; }
