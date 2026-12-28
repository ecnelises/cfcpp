/* cf-test
purpose = "Expand an enclosing class pack before deducing the trailing member pack."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_prefix.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_prefix;
int main() { return X<int, short>{}.f(List<int, short, int, short>{}); }
