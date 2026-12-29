/* cf-test
purpose = "A global function can be named from nested namespaces."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
int f();
namespace L {
namespace B {
class X {
  friend int ::f();
  static constexpr int x = 42;
};
} // namespace B
} // namespace L
int f() { return L::B::X::x; }
int main() { return f(); }
