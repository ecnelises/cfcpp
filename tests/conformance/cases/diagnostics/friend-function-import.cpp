/* cf-test
purpose = "A using-declaration alone does not declare the target function in its namespace."
clauses = ["dcl.meaning", "namespace.udecl"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace A {
int f();
}
namespace L {
using A::f;
}
namespace B {
class X {
  friend int L::f(); // cf-fail
  static constexpr int x = 42;
};
} // namespace B
int A::f() { return B::X::x; }
int main() { return A::f(); }
