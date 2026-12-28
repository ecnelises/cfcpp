/* cf-test
purpose = "Compare associated constraints and exception conditions independently when completing a declaration."
clauses = ["temp.over.link", "temp.inst", "module.import", "except.spec", "temp.constr.decl"]
units = ["units/semantic_fwd_combined.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_combined;
static_assert(noexcept(f(42)));
template<class U>
  requires(sizeof(U) > 1 && alignof(U) > 1)
int f(U x) noexcept(sizeof(U) < 8)
  requires(sizeof(U) < 8)
{
  return x;
}
int main() { return f(42); }
