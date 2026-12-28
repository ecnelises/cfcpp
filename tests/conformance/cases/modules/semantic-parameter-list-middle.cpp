/* cf-test
purpose = "Match a fixed element before deducing the tail of a list."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_middle.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_middle;
int main() { return f(List<int, int, short>{}); }
