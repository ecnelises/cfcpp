/* cf-test
purpose = "Deduce pointee types from a list of pointers."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_ptr.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_ptr;
int main() { return f(List<int *, short *>{}); }
