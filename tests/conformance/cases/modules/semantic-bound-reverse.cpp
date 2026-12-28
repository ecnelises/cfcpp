/* cf-test
purpose = "Deduce an imported function parameter type from the argument to a nested template."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_bound_reverse.cppm"]
mode = "run"
result = 42
*/
import semantic_bound_reverse;
int main() { return get(Tag<42>{}); }
