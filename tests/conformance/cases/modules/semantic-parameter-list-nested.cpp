/* cf-test
purpose = "Keep an expansion inside the innermost of two class template arguments."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_nested;
int main() { return f(List<List<int, short>>{}); }
