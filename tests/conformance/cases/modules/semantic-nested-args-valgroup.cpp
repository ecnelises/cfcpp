/* cf-test
purpose = "Expand a class pattern once per deduced integer argument."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_valgroup.cppm"]
mode = "run"
result = 42
*/
import semantic_nested_args_valgroup;
int main() { return f(List<Seq<13>, Seq<29>>{}); }
