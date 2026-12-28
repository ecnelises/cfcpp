/* cf-test
purpose = "Prefer a non-template from the associated namespace to a generic provider overload."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_nontemplate.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_nontemplate;
namespace N {
struct X {};
int pick(X) { return 42; }
} // namespace N
int main() { return run(N::X{}); }
