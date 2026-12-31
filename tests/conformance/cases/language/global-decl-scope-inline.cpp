/* cf-test
purpose = "Retain an inline specifier on a qualified friend."
clauses = ["class.friend", "dcl.inline"]
mode = "run"
result = 42
*/
int f();
class B {
  friend inline int ::f();
  static constexpr int n = 42;
};
inline int f() { return B::n; }
int main() { return f(); }
