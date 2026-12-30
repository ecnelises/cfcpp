/* cf-test
purpose = "A parenthesized template name preserves the exception specification used by a call."
clauses = ["dcl.meaning", "expr.unary.noexcept"]
mode = "run"
result = 42
*/
template<class T> T(f)(T x) noexcept(noexcept(x + 1)) { return x + 1; }
static_assert(noexcept(f(1)));
int main() { return f(41); }
