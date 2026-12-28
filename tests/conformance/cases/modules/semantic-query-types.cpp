/* cf-test
purpose = "Allow an empty type pack in a nested imported concept-id."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_types.cppm"]
mode = "run"
result = 42
*/
import semantic_query_types;
int main() { return choose(0); }
