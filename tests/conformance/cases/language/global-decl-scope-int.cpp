/* cf-test
purpose = "Match a global function returning int in a nested grant."
clauses = ["class.friend", "dcl.meaning"]
mode = "run"
result = 42
*/
int f();
namespace N {
class B {
  static constexpr int n = 42;
  friend int ::f();
};
} // namespace N
int f() { return N::B::n; }
int main() { return f(); }
