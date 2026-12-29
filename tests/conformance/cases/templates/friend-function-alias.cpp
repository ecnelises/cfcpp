/* cf-test
purpose = "Follow a sibling namespace alias to its actual target."
clauses = ["dcl.meaning", "namespace.alias"]
mode = "run"
result = 42
*/
namespace L {
namespace C {
int f();
}
namespace B {
namespace A = C;
class X {
  friend int A::f();
  static constexpr int x = 42;
};
} // namespace B
} // namespace L
int L::C::f() { return L::B::X::x; }
int main() { return L::C::f(); }
