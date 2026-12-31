/* cf-test
purpose = "Accept a cv-qualified scalar return type."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
const int f();
namespace N {
class B {
  static constexpr int n = 42;
  friend const int ::f();
};
} // namespace N
const int f() { return N::B::n; }
int main() { return f(); }
