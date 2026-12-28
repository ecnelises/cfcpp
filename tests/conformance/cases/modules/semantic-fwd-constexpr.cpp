/* cf-test
purpose = "Evaluate a constexpr specialization when its definition completes an imported declaration."
clauses = ["temp.over.link", "temp.inst", "module.import"]
units = ["units/semantic_fwd_constexpr.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_constexpr;
template<class U> constexpr int value(U x) { return int(x); }
static_assert(value(42) == 42);
int main() { return value(42); }
