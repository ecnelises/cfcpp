/* cf-test
purpose = "Substitute an explicit type argument when ordinary lookup found no template."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_adl_explicit.cppm"]
mode = "run"
result = 42
*/
import semantic_adl_explicit;
namespace N {
struct X {};
template<class T> int pick(T) { return 42; }
} // namespace N
int main() { return run(N::X{}); }
