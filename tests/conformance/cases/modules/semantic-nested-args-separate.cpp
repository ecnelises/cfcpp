/* cf-test
purpose = "Bind one list and a matching pack of class objects in separate parameters."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_separate.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_separate;
int main() { return f(List<int, short>{}, Box<int>{}, Box<short>{}); }
