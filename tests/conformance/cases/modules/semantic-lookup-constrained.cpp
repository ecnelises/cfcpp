/* cf-test
purpose = "Consider an associated constrained function template after argument substitution."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_constrained.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_constrained;
namespace N {
struct X {};
template<class T>
  requires(sizeof(T) == 1)
int pick(T) {
  return 42;
}
} // namespace N
int main() { return run(N::X{}); }
