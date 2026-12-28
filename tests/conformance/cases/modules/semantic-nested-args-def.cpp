/* cf-test
purpose = "Evaluate a dependent default using the deduced inner pack size."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_def.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_def;
int main() { return f(List<int, short>{}); }
