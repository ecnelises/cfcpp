/* cf-test
purpose = "Expand an alias template in the pattern of an imported parameter."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_alias;
int main() { return f(List<int, short>{}); }
