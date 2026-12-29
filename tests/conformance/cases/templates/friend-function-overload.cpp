/* cf-test
purpose = "Select among non-template functions by parameter type."
clauses = ["class.friend"]
mode = "run"
result = 42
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
int L::f(int) { return B::X::x; }
int L::f(char) { return 2; }
int main() { return L::f(5); }
