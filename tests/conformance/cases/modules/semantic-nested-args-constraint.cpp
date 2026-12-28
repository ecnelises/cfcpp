/* cf-test
purpose = "Form a trailing constraint from the deduced inner pack size."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_constraint.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_constraint;
int main() { return f(List<int, short>{}); }
