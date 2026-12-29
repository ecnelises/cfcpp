/* cf-test
purpose = "Do not grant access to the hidden outer namespace function."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
namespace L {
int f();
}
namespace B {
namespace L {
int f();
}
class X {
  friend int L::f();
  static constexpr int x = 42;
};
} // namespace B
int L::f() {
  return B::X::x; // cf-fail
}
int main() { return L::f(); }
