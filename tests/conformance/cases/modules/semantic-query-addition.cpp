/* cf-test
purpose = "Use both scalar and dependent queries in an imported arithmetic argument."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_addition.cppm"]
mode = "run"
result = 42
*/
import semantic_query_addition;
int main() { return choose(0); }
