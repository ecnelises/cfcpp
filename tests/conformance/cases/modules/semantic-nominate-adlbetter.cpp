/* cf-test
purpose = "Combine nominated overloads with a better match found through ADL."
clauses = ["module.reach", "namespace.udir", "temp.dep.candidate"]
units = ["units/semantic_nominate_adlbetter.cppm"]
mode = "run"
result = 42
*/
import semantic_nominate_adlbetter;
namespace N {
struct X {
  operator int() const { return 1; }
};
int pick(X) { return 42; }
} // namespace N
int main() { return run(N::X{}); }
