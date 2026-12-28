/* cf-test
purpose = "A pack inside a template argument list forms one function parameter."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_free.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_free;
int main() { return f(List<int, short>{}); }
