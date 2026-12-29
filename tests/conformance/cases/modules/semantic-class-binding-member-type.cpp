/* cf-test
purpose = "A method computes the size of an alias with a dependent bound."
clauses = ["module.import", "dcl.typedef", "expr.sizeof"]
units = ["units/semantic_class_binding_member_type.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_member_type;
int main() { return X<int>{}.f() + 26; }
