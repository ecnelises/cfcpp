/* cf-test
purpose = "Rebuild the complete multi-token scalar operand of an imported sizeof."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_unsigned.cppm"]
mode = "run"
result = 42
*/
import semantic_query_unsigned;
int main() { return choose(0); }
