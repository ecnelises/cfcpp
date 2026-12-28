/* cf-test
purpose = "Treat unsuccessful ADL in an imported simple requirement as an unsatisfied constraint."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_adl_cond.cppm"]
mode = "run"
result = 42
*/
import semantic_adl_cond;
namespace N {
struct X {};
int pick(X) { return 42; }
} // namespace N
int main() { return run(N::X{}) + run(1); }
