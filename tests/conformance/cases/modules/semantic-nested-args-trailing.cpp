/* cf-test
purpose = "Use a default list argument after deduction from another parameter."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_trailing.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_trailing;
int main() { return f(List<int, short>{}); }
