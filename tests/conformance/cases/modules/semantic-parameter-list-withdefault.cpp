/* cf-test
purpose = "Keep the default of a parameter following a nested expansion."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_withdefault.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_withdefault;
int main() { return f(List<int, short>{}); }
