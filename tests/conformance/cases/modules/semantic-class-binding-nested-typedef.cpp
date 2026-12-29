/* cf-test
purpose = "An imported member class resolves its own constants and aliases using the enclosing parameter."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_class_binding_nested_typedef.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_nested_typedef;
int main() { return sizeof(X<int>::Y) / sizeof(int) + 38; }
