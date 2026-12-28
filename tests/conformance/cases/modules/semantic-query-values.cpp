/* cf-test
purpose = "Allow a pack of constant parameters to take no arguments."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_values.cppm"]
mode = "run"
result = 42
*/
import semantic_query_values;
int main() { return choose(0); }
