/* cf-test
purpose = "An invalid pointer element in a pack makes a type requirement false without poisoning the next specialization."
clauses = ["temp.variadic", "module.import", "temp.alias", "expr.prim.req.type"]
units = ["units/semantic_expand_sfinae.cppm"]
mode = "run"
result = 42
*/
import semantic_expand_sfinae;
static_assert(Has<> && Has<char> && !Has<int &> && Has<int, char>);
int main() { return 42; }
