/* cf-test
purpose = "Match a nested expansion against a separate function parameter pack."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_same.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_same;
int main() { return f(List<int, short>{}, 1, short()); }
