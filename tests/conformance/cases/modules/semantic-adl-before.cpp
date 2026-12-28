/* cf-test
purpose = "Keep a later provider template outside the empty ordinary lookup set."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_adl_before.cppm"]
mode = "run"
result = 42
*/
import semantic_adl_before;
namespace N {
struct X {};
template<class V> int pick(V) { return 42; }
} // namespace N
int main() { return run(N::X{}); }
