/* cf-test
purpose = "Separate the constraints of overloads with the same template argument."
clauses = ["temp.constr.atomic", "temp.constr.constr", "expr.prim.req"]
mode = "run"
result = 42
*/
struct X {
  int n;
};
template <class T>
  requires requires(T t) { t.n; }
int read(T, int) {
  return 1;
}
template <class T>
  requires requires(T t) { read(t, 0); }
int read(T t) {
  return t.n;
}
int main() { return read(X{42}); }
