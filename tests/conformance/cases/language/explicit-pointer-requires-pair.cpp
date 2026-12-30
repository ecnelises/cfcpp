/* cf-test
purpose = "Check functional conversion requirements for both dependent types."
clauses = ["expr.type.conv", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class P, class T>
concept C = requires(P p) { T(p); };
static_assert(C<int *, unsigned long long>);
static_assert(!C<int *, int>);
int main() { return 42; }
