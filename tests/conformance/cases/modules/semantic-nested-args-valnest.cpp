/* cf-test
purpose = "Deduce the integer sequence of a single nested specialization."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_valnest.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_valnest;
int main() { return f(List<Seq<13, 29>>{}); }
