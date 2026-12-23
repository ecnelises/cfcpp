/* cf-test
purpose = "A pointer returned before explicit specialization retains type identity."
clauses = ["temp.inst","temp.expl.spec"]
mode = "run"
result = 42
*/
template <class T> struct A {
  T n;
};
A<int> *f(A<int> *v) { return v; }
template <> struct A<int> {
  int i = 42;
};
int main() {
  A<int> a;
  return f(&a)->i;
}
