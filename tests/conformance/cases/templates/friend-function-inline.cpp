/* cf-test
purpose = "Include the inline namespace of the target."
clauses = ["dcl.meaning", "namespace.def"]
mode = "run"
result = 42
*/
namespace L {
inline namespace V {
int f();
}
} // namespace L
namespace B {
class X {
  friend int L::f();
  static constexpr int x = 42;
};
} // namespace B
int L::V::f() { return B::X::x; }
int main() { return L::f(); }
