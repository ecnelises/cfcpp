/* cf-test
purpose = "Preserve friendship across an unqualified definition in the target namespace."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
namespace L {
int f();
namespace B {
class X {
  friend int L::f();
  static constexpr int x = 42;
};
} // namespace B
int f() { return B::X::x; }
} // namespace L
int main() { return L::f(); }
