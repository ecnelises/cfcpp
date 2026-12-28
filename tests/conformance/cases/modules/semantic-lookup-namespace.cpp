/* cf-test
purpose = "Preserve the unqualified call made from a named namespace in the provider."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_namespace.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_namespace;
namespace N {
struct X {};
int pick(X) { return 42; }
} // namespace N
int main() { return api::run(N::X{}); }
