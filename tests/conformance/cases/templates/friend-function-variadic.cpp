/* cf-test
purpose = "Match an existing ellipsis parameter list."
clauses = ["dcl.meaning"]
mode = "run"
result = 42
*/
namespace L {
int f(int, ...);
namespace B {
class X {
  friend int L::f(int, ...);
  static constexpr int x = 42;
};
} // namespace B
int f(int, ...) { return B::X::x; }
} // namespace L
int main() { return L::f(5); }
