/* cf-test
purpose = "Compose a defaulted type and its dependent value in an empty argument list."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_chain.cppm"]
mode = "run"
result = 42
*/
import semantic_query_chain;
int main() { return choose(0); }
