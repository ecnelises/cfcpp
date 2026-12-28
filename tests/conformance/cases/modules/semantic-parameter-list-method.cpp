/* cf-test
purpose = "Deduce a member pack independently from an unrelated enclosing pack."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_method.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_method;
int main() { return X<int, short>{}.f(List<int, short>{}); }
