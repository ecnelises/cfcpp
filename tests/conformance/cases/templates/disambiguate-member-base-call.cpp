/* cf-test
purpose = "Use the qualified base template member of a dependent object."
clauses = ["temp.names", "expr.ref"]
mode = "run"
result = 42
*/
struct B {
  template<class T> int f(T n) { return n; }
};
struct D : B {};
template<class T> int eval(T &t) { return t.B::template f<int>(42); }
int main() {
  D d;
  return eval(d);
}
