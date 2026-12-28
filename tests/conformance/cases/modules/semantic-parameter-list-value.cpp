/* cf-test
purpose = "Deduce and fold a pack of integer template arguments."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_value.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_value;
int main() { return f(Seq<13, 29>{}); }
