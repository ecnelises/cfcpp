/* cf-test
purpose = "Discard a different fixed tag before re-entering the same requirement."
clauses = ["temp.deduct.call", "temp.deduct.type", "expr.prim.req", "temp.constr.decl"]
mode = "run"
result = 42
*/
template <class C, class D> struct Stamp {};
template <class D> using System = Stamp<int, D>;
template <class D> using Local = Stamp<char, D>;
int f(const System<int> &) { return 42; }
template <class D>
  requires requires { f(Stamp<int, D>{}); }
int f(const Stamp<char, D> &) {
  return 0;
}
int main() { return f(System<int>{}); }
