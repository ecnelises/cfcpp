/* cf-test
purpose = "Preserve a non-throwing declaration when granting access."
clauses = ["dcl.meaning", "except.spec"]
mode = "run"
result = 42
*/
namespace L {
int f() noexcept;
namespace B {
class X {
  friend int L::f() noexcept;
  static constexpr int x = 42;
};
} // namespace B
} // namespace L
int L::f() noexcept { return B::X::x; }
int main() { return L::f(); }
