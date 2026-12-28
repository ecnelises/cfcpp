/* cf-test
purpose = "Deduce a list of const lvalue references."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_ref.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_ref;
int main() { return f(List<const int &, const short &>{}); }
