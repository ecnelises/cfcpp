/* cf-test
purpose = "An alias can use an earlier class constant as a template argument."
clauses = ["module.import", "class.static.data", "temp.arg.nontype"]
units = ["units/semantic_class_binding_alias_argument.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_alias_argument;
int main() { return sizeof(X<int>) + 38; }
