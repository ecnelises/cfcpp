/* cf-test
purpose = "Retain namespace internal linkage across a friend redeclaration."
clauses = ["dcl.meaning", "basic.link"]
mode = "run"
result = 42
*/
namespace L {
static int f(int);
namespace B {
class X {
  friend int L::f(int);
  static constexpr int x = 42;
};
} // namespace B
static int f(int) { return B::X::x; }
} // namespace L
int main() { return L::f(5); }
