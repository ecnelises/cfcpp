/* cf-test
purpose = "Keep grouping of a conjunction in a dependent exception specification."
clauses = ["temp.over.link", "temp.inst", "module.import", "except.spec"]
units = ["units/semantic_fwd_conjunction.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_conjunction;
static_assert(noexcept(f(1)));
template<class U> int f(U x) noexcept(sizeof(U) == 4 && alignof(U) == 4) {
  return x;
}
int main() { return f(42); }
