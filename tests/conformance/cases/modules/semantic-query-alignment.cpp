/* cf-test
purpose = "Retain the result type of a scalar alignment query in the ordering expression."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_alignment.cppm"]
mode = "run"
result = 42
*/
import semantic_query_alignment;
int main() { return choose(0); }
