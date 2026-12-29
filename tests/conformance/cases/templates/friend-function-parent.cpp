/* cf-test
purpose = "Grant access to the function in the parent namespace."
clauses = ["dcl.meaning", "class.friend"]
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
} // namespace L
int L::f() { return B::X::x; }
int main() { return L::f(); }
