/* cf-test
purpose = "An alias, a constant, a bounded alias and another constant are declared in that order."
clauses = ["module.import", "dcl.typedef", "class.static.data", "dcl.array"]
units = ["units/semantic_class_binding_interleaved.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_interleaved;
int main() { return sizeof(X<int>) / sizeof(int) + 26; }
