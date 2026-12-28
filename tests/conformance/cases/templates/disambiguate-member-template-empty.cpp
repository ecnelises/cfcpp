/* cf-test
purpose = "Select only templates following a written empty argument list."
clauses = ["temp.names", "expr.ref"]
mode = "run"
result = 42
*/
struct X {
  int f(int x) { return 1; }
  template<class T> int f(T n) { return n; }
};
int main() {
  X x;
  return x.template f<>(42);
}
