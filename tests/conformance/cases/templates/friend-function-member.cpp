/* cf-test
purpose = "Keep a qualified class member friend bound to the member."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
namespace L {
struct A {
  static int f(int);
};
namespace B {
class X {
  friend int A::f(int);
  static constexpr int x = 42;
};
} // namespace B
} // namespace L
int L::A::f(int) { return B::X::x; }
int main() { return L::A::f(2); }
