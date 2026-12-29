/* cf-test
purpose = "An imported array typedef uses the value of a preceding deduced constant."
clauses = ["module.import", "dcl.typedef", "dcl.array"]
units = ["units/semantic_class_binding_typedef.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_typedef;
int main() { return sizeof(X<int>) / sizeof(int) + 38; }
