/* cf-test
purpose = "Evaluate a dependent exception condition for two specializations before the definition."
clauses = ["temp.over.link", "temp.inst", "module.import", "except.spec"]
units = ["units/semantic_fwd_condition.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_condition;
static_assert(noexcept(f(1)));
static_assert(!noexcept(f(char())));
template<class U> int f(U n) noexcept(sizeof(U) > 1) { return n; }
int main() { return f(42); }
