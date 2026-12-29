/* cf-test
purpose = "Substitute a permutation of constant arguments in the qualifier of a static member."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_other_value_order.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_other_value_order;
int main() { return X<1, 42>{}.f(); }
