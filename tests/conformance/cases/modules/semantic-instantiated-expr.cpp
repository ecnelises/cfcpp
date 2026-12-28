/* cf-test
purpose = "Select a different specialization after the provider already used one."
clauses = ["module.interface", "temp.inst", "temp.explicit", "basic.link"]
units = ["units/semantic_instantiated_expr.cppm"]
mode = "run"
result = 42
*/
import semantic_instantiated_expr;
int main() { return total() + int(add(11L)); }
