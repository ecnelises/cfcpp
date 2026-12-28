/* cf-test
purpose = "Deduce a constant pack after a fixed leading argument."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_valfixed.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_valfixed;
int main() { return f(Seq<2, 13, 29>{}); }
