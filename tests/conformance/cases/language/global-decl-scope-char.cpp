/* cf-test
purpose = "Grant access across namespace boundaries with a char result."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
namespace A {
char f();
}
namespace N {
class B {
  static constexpr int n = 42;
  friend char ::A::f();
};
} // namespace N
char A::f() { return N::B::n; }
int main() { return A::f(); }
