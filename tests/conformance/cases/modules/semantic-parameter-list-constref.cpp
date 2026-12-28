/* cf-test
purpose = "Deduce a list of types through a const reference."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_constref.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_constref;
int main() { return f(List<int, short>{}); }
