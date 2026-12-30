/* cf-test
purpose = "A narrowing functional cast makes a simple requirement unsatisfied."
clauses = ["expr.type.conv", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class T>
concept C = requires(T t) { int(t); };
static_assert(!C<int *>);
int main() { return 42; }
