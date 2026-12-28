/* cf-test
purpose = "Expand a sequence of distinct unary class specializations as arguments."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_group.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_group;
int main() { return f(List<List<int>, List<short>>{}); }
