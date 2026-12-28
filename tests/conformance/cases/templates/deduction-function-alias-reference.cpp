/* cf-test
purpose = "Compose a named declarator with a function or member pointer alias and preserve an outer reference during deduction."
clauses = ["temp.alias", "temp.deduct.call", "temp.deduct.type", "dcl.fct"]
mode = "run"
result = 42
*/
template<class R> using Function = R(int);
template<class R> using Pointer = R (*)(int);
int read(int n) { return n + 1; }
int other(int n) { return n + 2; }
struct X { int get(int x) const { return x + 3; } };
template<class R> using Method = R (X::*)(int) const;
template<class R> int run(Function<R> &f) { return f(9); }
template<class R> int apply(Pointer<R> p) { return p(9); }
template<class R> int replace(Pointer<R> &p) {
  p = other;
  return p(9);
}
template<class R> int invoke(const Method<R> &f) {
  return (X{}.*f)(8);
}
int main() {
  auto p = &read;
  int total = run(read) + apply(read) + replace(p) + invoke(&X::get);
  return p == other ? total : 1;
}
