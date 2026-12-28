/* cf-test
purpose = "A qualified call through several using-directives still suppresses ADL."
clauses = ["module.reach", "namespace.udir", "namespace.qual"]
units = ["units/semantic_nominate_qualno.cppm"]
mode = "run"
result = 42
*/
import semantic_nominate_qualno;
namespace N {
struct X {
  operator int() const { return 1; }
};
int pick(X) { return 0; }
} // namespace N
int main() { return run(N::X{}); }
