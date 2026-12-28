/* cf-test
purpose = "Deduce both a variadic template and its type arguments."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_typehead.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_typehead;
int main() { return f(List<int, short>{}); }
