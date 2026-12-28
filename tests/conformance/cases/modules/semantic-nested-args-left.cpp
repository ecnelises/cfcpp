/* cf-test
purpose = "Substitute explicit arguments before a fixed trailing type."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_left.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_left;
int main() { return f<int, short>(List<int, short, int>{}); }
