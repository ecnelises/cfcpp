/* cf-test
purpose = "Combine the provider overload for an integer with an importer candidate found by ADL."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_ordinary.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_ordinary;
int pick(int) { return 0; }
namespace N {
struct X {};
int pick(X) { return 22; }
} // namespace N
int main() { return run(1) + run(N::X{}); }
