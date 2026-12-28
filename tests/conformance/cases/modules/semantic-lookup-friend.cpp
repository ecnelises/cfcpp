/* cf-test
purpose = "Find a hidden friend of the substituted argument from a bound module call."
clauses = ["temp.dep.candidate", "module.reach", "basic.lookup.argdep"]
units = ["units/semantic_lookup_friend.cppm"]
mode = "run"
result = 42
*/
import semantic_lookup_friend;
namespace N {
struct X {
  friend int pick(X) { return 42; }
};
} // namespace N
int main() { return run(N::X{}); }
