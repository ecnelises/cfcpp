/* cf-test
purpose = "Suppress argument-dependent lookup for a qualified provider call."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_qualified.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_qualified;
namespace N {
struct X {};
int pick(X) { return 0; }
} // namespace N
int main() { return run(N::X{}); }
