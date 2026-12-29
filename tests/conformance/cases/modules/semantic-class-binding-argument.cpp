/* cf-test
purpose = "A static constant supplies an argument in a non-static field type."
clauses = ["module.import", "class.static.data", "temp.arg.nontype"]
units = ["units/semantic_class_binding_argument.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_argument;
int main() { return sizeof(X<int>) + 38; }
