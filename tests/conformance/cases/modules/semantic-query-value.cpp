/* cf-test
purpose = "Apply an omitted constant argument before comparing imported atomic mappings."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_value.cppm"]
mode = "run"
result = 42
*/
import semantic_query_value;
int main() { return choose(0); }
