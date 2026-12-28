/* cf-test
purpose = "Stop the inner expansion before the next function parameter."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_second.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_second;
int main() { return f(List<int, short>{}, 17); }
