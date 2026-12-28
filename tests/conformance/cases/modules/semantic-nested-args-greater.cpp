/* cf-test
purpose = "A parenthesized comparison does not close the enclosing argument list."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_greater.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_greater;
int main() { return f<int, short>(List<int, short>{}, Seq<1, 1>{}); }
