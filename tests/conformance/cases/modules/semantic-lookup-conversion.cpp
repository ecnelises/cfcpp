/* cf-test
purpose = "Let an exact hidden friend win against a user-defined conversion to a scalar."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_conversion.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_conversion;
namespace N {
struct X {
  operator long() const { return 1; }
  friend int pick(X) { return 42; }
};
} // namespace N
int main() { return run(N::X{}); }
