/* cf-test
purpose = "Evaluate the size of a function parameter inside the exception specification of an imported declaration."
clauses = ["temp.over.link", "temp.inst", "module.import", "except.spec"]
units = ["units/semantic_fwd_parameter_exception.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_parameter_exception;
static_assert(noexcept(f(42)));
template<class U> int f(U x) noexcept(sizeof(x) > 1) { return int(x); }
int main() { return f(42); }
