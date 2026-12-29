/* cf-test
purpose = "Resolve an alias whose globally qualified class arguments have been exchanged."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_other_via_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_other_via_alias;
int main() { return A::X<char, int>{}.f(); }
