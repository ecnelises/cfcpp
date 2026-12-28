/* cf-test
purpose = "Keep the result type of sizeof(int) in an imported auto argument."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_size.cppm"]
mode = "run"
result = 42
*/
import semantic_query_size;
int main() { return choose(0); }
