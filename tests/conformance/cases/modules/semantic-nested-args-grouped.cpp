/* cf-test
purpose = "Identify a function parameter pack after an argument containing a comparison."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_grouped.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_grouped;
int main() { return f<int, short>(List<int, short>{}, Seq<1>{}, Seq<1>{}); }
