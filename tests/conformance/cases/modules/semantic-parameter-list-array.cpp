/* cf-test
purpose = "Deduce array element types under a fixed bound in a list."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_array.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_array;
int main() { return f(List<int[2], short[2]>{}); }
