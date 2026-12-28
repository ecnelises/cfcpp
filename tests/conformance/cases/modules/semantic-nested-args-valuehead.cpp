/* cf-test
purpose = "Deduce both a variadic template and its integer arguments."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_valuehead.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_valuehead;
int main() { return f(Seq<13, 29>{}); }
