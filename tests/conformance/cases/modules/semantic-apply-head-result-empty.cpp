/* cf-test
purpose = "An empty explicit argument list still applies the concept parameter to the expression type."
clauses = ["module.import", "temp.constr.concept", "temp.variadic"]
years = [26]
units = ["units/semantic_apply_head_result_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_apply_head_result_empty;
int main() { return eval<Accept>(); }
