/* cf-test
purpose = "Find a namespace relative to an enclosing namespace."
clauses = ["dcl.meaning"]
mode = "run"
result = 42
*/
namespace L {
namespace C {
int f(int);
}
namespace B {
class X {
  friend int C::f(int);
  int plus(int n) { return n + 1; }
};
} // namespace B
} // namespace L
int L::C::f(int n) {
  L::B::X x;
  return x.plus(n);
}
int main() { return L::C::f(41); }
