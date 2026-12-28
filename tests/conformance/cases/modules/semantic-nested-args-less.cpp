/* cf-test
purpose = "Keep a less-than comparison within a grouped argument expansion."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_less.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_less;
int main() { return f<int, short>(List<int, short>{}, Seq<0, 1>{}); }
