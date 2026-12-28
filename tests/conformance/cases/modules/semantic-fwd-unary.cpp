/* cf-test
purpose = "Retain a unary operator on an unevaluated operand in a dependent exception condition."
clauses = ["temp.over.link", "temp.inst", "module.import", "except.spec"]
units = ["units/semantic_fwd_unary.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_unary;
static_assert(!noexcept(f(1)));
template<class U> int f(U x) noexcept(!sizeof(U)) { return x; }
int main() { return f(42); }
