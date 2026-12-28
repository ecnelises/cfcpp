/* cf-test
purpose = "Find a function by ADL after expanding an imported parameter pack."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_adl_pack.cppm"]
mode = "run"
result = 42
*/
import semantic_adl_pack;
namespace N {
struct X {};
int pick(X, int) { return 42; }
} // namespace N
int main() { return run(N::X{}, 2); }
