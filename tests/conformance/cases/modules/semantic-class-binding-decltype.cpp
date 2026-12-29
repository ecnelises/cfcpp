/* cf-test
purpose = "The declared type of a constant supplies a member type through decltype."
clauses = ["module.import", "class.static.data", "dcl.type.decltype"]
units = ["units/semantic_class_binding_decltype.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_decltype;
int main() { return sizeof(X<int>) + 38; }
