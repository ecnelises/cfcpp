/* cf-test
purpose = "A namespace-qualified permutation of class type arguments selects a different alias."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_other_reversed.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_other_reversed;
int main() { return A::X<char, int>{}.f(); }
