/* cf-test
purpose = "Deduce an argument list after an unrelated function parameter."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_fixed.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_fixed;
int main() { return f(1, List<int, short>{}); }
