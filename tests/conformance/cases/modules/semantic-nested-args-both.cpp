/* cf-test
purpose = "Keep distinct function slots for two named lists of the same type."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_both.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_both;
int main() { return f(List<int, short>{}, List<int, short>{}); }
