/* cf-test
purpose = "Distinguish a comparison inside a parenthesized fold operand from the start of a template argument list."
clauses = ["module.reach", "temp.dep", "temp.inst", "temp.variadic"]
units = ["units/semantic_qualified_nestedfold.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_nestedfold;
int main() { return small<int, short>() && !small<long long>() ? 42 : 1; }
