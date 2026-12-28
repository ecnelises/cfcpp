/* cf-test
purpose = "Propagate an explicit type argument into the ADL candidate set."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_explicit_type.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_explicit_type;
namespace N {
struct X {};
template<class U> int pick(X) { return sizeof(U) + 38; }
} // namespace N
int main() { return run(N::X{}); }
