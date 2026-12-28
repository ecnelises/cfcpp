/* cf-test
purpose = "Substitute an empty concept-id inside another imported concept."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_wrapped.cppm"]
mode = "run"
result = 42
*/
import semantic_query_wrapped;
int main() { return choose(0); }
