/* cf-test
purpose = "Add associated candidates to a provider overload set with two scalar overloads."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_overload.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_overload;
namespace N {
struct X {};
int pick(X) { return 42; }
} // namespace N
int main() { return run(N::X{}); }
