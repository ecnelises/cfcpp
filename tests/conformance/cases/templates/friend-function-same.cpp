/* cf-test
purpose = "Redeclare the function in the current namespace from a class friend."
clauses = ["dcl.meaning"]
mode = "run"
result = 42
*/
namespace L {
int f();
class X {
  friend int L::f();
  static constexpr int x = 42;
};
} // namespace L
int L::f() { return X::x; }
int main() { return L::f(); }
