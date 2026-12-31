/* cf-test
purpose = "Preserve a bool return type before a leading global qualifier."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
bool f();
namespace N {
class B {
  static constexpr int n = 42;
  friend bool ::f();
};
} // namespace N
bool f() { return N::B::n; }
int main() { return f() ? 42 : 0; }
