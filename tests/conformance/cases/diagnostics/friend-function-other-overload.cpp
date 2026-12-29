/* cf-test
purpose = "Do not extend friendship to an overload with another parameter."
clauses = ["class.friend", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
namespace L {
int f(int);
int f(char);
namespace B {
class X {
  friend int L::f(int);
  static constexpr int x = 42;
};
} // namespace B
} // namespace L
int L::f(char) {
  return B::X::x; // cf-fail
}
int main() { return L::f('5'); }
