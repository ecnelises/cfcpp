/* cf-test
purpose = "Order an empty concept-id and one supplying the defaulted type explicitly."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_type.cppm"]
mode = "run"
result = 42
*/
import semantic_query_type;
int main() { return choose(0); }
