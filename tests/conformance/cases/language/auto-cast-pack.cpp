/* cf-test
purpose = "Require one expression after parenthesized pack expansion."
clauses = ["expr.type.conv", "dcl.type.auto.deduct", "expr.prim.req"]
mode = "run"
result = 42
years = [23, 26]
*/
template <class... T>
concept Good = requires(T... v) { auto(v...); };
static_assert(!Good<> && Good<int> && !Good<int, int>);
int main() { return 42; }
