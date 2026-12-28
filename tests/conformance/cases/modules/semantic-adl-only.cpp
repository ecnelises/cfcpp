/* cf-test
purpose = "Resolve an imported unqualified call solely from the namespace of its argument."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_adl_only.cppm"]
mode = "run"
result = 42
*/
import semantic_adl_only;
namespace N {
struct X {};
int pick(X) { return 42; }
} // namespace N
int main() { return run(N::X{}); }
