/* cf-test
purpose = "Apply a member template default after expanding only the class pack."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_fixedclass.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_fixedclass;
int main() { return X<int, short>{}.f(List<int, short>{}); }
