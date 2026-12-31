/* cf-test
purpose = "Use a qualified friend during constant evaluation."
clauses = ["class.friend", "dcl.constexpr"]
mode = "run"
result = 42
*/
constexpr int f();
class B {
  friend constexpr int ::f();
  static constexpr int n = 42;
};
constexpr int f() { return B::n; }
static_assert(f() == 42);
int main() { return f(); }
