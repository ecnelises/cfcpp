/* cf-test
purpose = "A using-directive cannot supply the target of a qualified declaration."
clauses = ["dcl.meaning", "namespace.udir"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace A {
int f();
}
namespace L {
using namespace A;
}
namespace B {
class X {
  friend int L::f(); // cf-fail
  static constexpr int x = 42;
};
} // namespace B
int A::f() { return B::X::x; }
int main() { return A::f(); }
