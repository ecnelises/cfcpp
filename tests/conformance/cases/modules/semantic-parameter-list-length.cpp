/* cf-test
purpose = "Deduce a type list from a value and a pointer to the same specialization."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_length.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_length;
int main() { return f(List<int, short>{}, (List<int, short> *)nullptr); }
