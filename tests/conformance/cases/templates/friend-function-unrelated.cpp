/* cf-test
purpose = "Grant friendship across unrelated namespaces."
clauses = ["dcl.meaning"]
mode = "run"
result = 42
*/
namespace L {
int f();
}
namespace B {
class X {
  friend int L::f();
  static constexpr int x = 42;
};
} // namespace B
int L::f() { return B::X::x; }
int main() { return L::f(); }
