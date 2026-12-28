/* cf-test
purpose = "Preserve an alias operand that queries its own type parameter with sizeof."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_mapped_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_mapped_alias;
int main() { return choose(0); }
