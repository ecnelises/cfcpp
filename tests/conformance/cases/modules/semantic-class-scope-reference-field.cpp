/* cf-test
purpose = "A reference field to the current class is valid without constructing the object."
clauses = ["module.import", "temp.local"]
units = ["units/semantic_class_scope_reference_field.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_reference_field;
int main() { return sizeof(X<int>) > 0 ? 42 : 1; }
