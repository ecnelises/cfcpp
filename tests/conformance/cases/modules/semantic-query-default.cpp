/* cf-test
purpose = "Compare an imported empty concept-id with an explicit size query after applying its type default."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_default.cppm"]
mode = "run"
result = 42
*/
import semantic_query_default;
int main() { return choose(0); }
