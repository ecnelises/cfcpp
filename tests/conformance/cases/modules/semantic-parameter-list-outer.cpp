/* cf-test
purpose = "Match the complete enclosing list while deducing separate call arguments."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_outer.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_outer;
int main() { return X<int, short>{}.f(List<int, short>{}, 1, short()); }
