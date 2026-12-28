/* cf-test
purpose = "Keep a fixed type query in the condition of an imported conditional argument."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_condition.cppm"]
mode = "run"
result = 42
*/
import semantic_query_condition;
int main() { return choose(0); }
