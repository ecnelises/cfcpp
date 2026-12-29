/* cf-test
purpose = "A forward declaration does not bind a subsequent member template parameter to the class slot."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_other_forward_method.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_other_forward_method;
int main() { return X<char>{}.f(38); }
