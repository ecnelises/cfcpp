/* cf-test
purpose = "Deduce each type twice within an expanded pair."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_paired.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_paired;
int main() { return f(List<Pair<int, int>, Pair<short, short>>{}); }
