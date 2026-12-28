/* cf-test
purpose = "Keep a dependent exception specification on a list parameter template."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_condno.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_condno;
int main() { return f(List<int, short>{}); }
