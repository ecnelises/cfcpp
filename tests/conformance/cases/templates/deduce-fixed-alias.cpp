/* cf-test
purpose = "Match the fixed argument of an expanded alias before constraint satisfaction."
clauses = ["temp.deduct.call", "temp.deduct.type", "temp.alias", "expr.prim.req"]
mode = "run"
result = 42
*/
template <class C, class D> struct Stamp {};
template <class D> using System = Stamp<int, D>;
template <class D> using Local = Stamp<char, D>;
int f(const System<int> &) { return 42; }
template <class D>
  requires requires { f(System<D>{}); }
int f(const Local<D> &) {
  return 0;
}
int main() { return f(System<int>{}); }
