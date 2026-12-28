/* cf-test
purpose = "Repeat an ADL-only lookup for the individual operands of a fold expression."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_adl_fold.cppm"]
mode = "run"
result = 42
*/
import semantic_adl_fold;
namespace N {
struct X {};
int pick(X) { return 21; }
} // namespace N
int main() { return run(N::X{}, N::X{}); }
