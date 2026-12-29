/* cf-test
purpose = "Resolve the qualifier itself through a using-directive."
clauses = ["dcl.meaning", "namespace.udir"]
mode = "run"
result = 42
*/
namespace L {
namespace N {
int f();
}
} // namespace L
using namespace L;
namespace B {
class X {
  friend int N::f();
  static constexpr int x = 42;
};
} // namespace B
int L::N::f() { return B::X::x; }
int main() { return N::f(); }
