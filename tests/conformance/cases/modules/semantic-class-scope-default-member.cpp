/* cf-test
purpose = "A member type default can use a qualified class alias."
clauses = ["module.import", "temp.param"]
units = ["units/semantic_class_scope_default_member.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_default_member;
int main() { return X<int>::f(); }
