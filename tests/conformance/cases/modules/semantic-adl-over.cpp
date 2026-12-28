/* cf-test
purpose = "Combine ADL with only the ordinary declarations from the nearest scope."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_adl_over.cppm"]
mode = "run"
result = 42
*/
import semantic_adl_over;
namespace N {
struct X {
  operator int() const { return 0; }
};
int pick(X) { return 42; }
} // namespace N
int main() { return API::run(N::X{}); }
