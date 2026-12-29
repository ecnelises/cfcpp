/* cf-test
purpose = "A leading scope operator bypasses a shadowing namespace."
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
  friend int ::L::f();
  static constexpr int x = 42;
};
} // namespace B
int L::f() { return B::X::x; }
int main() { return L::f(); }
