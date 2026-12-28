/* cf-test
purpose = "Match values deduced from two separately supplied sequences."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_valueagree.cppm"]
mode = "run"
result = 42
*/
import semantic_parameter_list_valueagree;
int main() { return f(Seq<13, 29>{}, Seq<13, 29>{}); }
