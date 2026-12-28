/* cf-test
purpose = "Resolve a named list as a single object in the imported definition."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_names.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_names;
int main() { return f(List<int, short>{}); }
