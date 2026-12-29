/* cf-test
purpose = "Retain a default from the namespace declaration."
clauses = ["dcl.meaning", "dcl.fct.default"]
mode = "run"
result = 42
*/
namespace L {
int f(int n = 41);
namespace B {
class X {
  friend int L::f(int n);
  int plus(int n) { return n + 1; }
};
} // namespace B
} // namespace L
int L::f(int n) {
  B::X x;
  return x.plus(n);
}
int main() { return L::f(); }
