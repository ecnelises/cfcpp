/* cf-test
purpose = "Substitute an explicit non-type argument before ordering associated function templates."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_explicit_value.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_explicit_value;
namespace N {
struct X {};
template<int I> int pick(X) { return I + 2; }
} // namespace N
int main() { return run<40>(N::X{}); }
