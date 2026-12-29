/* cf-test
purpose = "Use the nearer namespace for a relative qualifier."
clauses = ["class.friend"]
mode = "run"
result = 42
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
int B::L::f() { return B::X::x; }
int main() { return B::L::f(); }
