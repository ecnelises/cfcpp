/* cf-test
purpose = "Resolve a globally anchored namespace after a long type specifier."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
namespace A {
long f();
}
namespace N {
class B {
  static constexpr int n = 42;
  friend long ::A::f();
};
} // namespace N
long A::f() { return N::B::n; }
int main() { return A::f(); }
