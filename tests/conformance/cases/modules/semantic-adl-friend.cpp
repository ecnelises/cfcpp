/* cf-test
purpose = "Discover a hidden friend with no ordinary declaration in the provider."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_adl_friend.cppm"]
mode = "run"
result = 42
*/
import semantic_adl_friend;
namespace N {
struct X {
  friend int pick(X) { return 42; }
};
} // namespace N
int main() { return run(N::X{}); }
