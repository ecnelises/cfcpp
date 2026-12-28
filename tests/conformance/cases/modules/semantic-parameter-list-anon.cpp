/* cf-test
purpose = "Bind a temporary to an unnamed rvalue reference with a nested expansion."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_anon.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_anon;
int main() { return f(List<int, short>{}); }
