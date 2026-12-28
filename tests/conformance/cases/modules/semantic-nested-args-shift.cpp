/* cf-test
purpose = "Keep a right shift within a grouped argument expansion."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_shift.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_shift;
int main() { return f<int, short>(List<int, short>{}, Seq<2, 1>{}); }
