/* cf-test
purpose = "Match a function with unsigned result in an explicitly named namespace."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
namespace A {
unsigned f();
}
namespace N {
class B {
  static constexpr int n = 42;
  friend unsigned ::A::f();
};
} // namespace N
unsigned A::f() { return N::B::n; }
int main() { return A::f(); }
