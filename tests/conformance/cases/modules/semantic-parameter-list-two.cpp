/* cf-test
purpose = "Require two independent lists to deduce the same type pack."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_two.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_two;
int main() { return f(List<int, short>{}, List<int, short>{}); }
