/* cf-test
purpose = "Use the type supplied by a concept-id while the other argument remains dependent."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_mapped_mixed.cppm"]
mode = "run"
result = 42
*/
import semantic_mapped_mixed;
int main() { return choose(0); }
