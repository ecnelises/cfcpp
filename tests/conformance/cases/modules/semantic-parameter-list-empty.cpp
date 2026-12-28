/* cf-test
purpose = "An empty expansion inside a class template still requires one object."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_empty;
int main() { return f(List<>{}); }
