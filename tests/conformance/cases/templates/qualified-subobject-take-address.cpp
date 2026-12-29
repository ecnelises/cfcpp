/* cf-test
purpose = "Parenthesize the qualified field to take its address in a bound object."
clauses = ["temp.dep.type", "expr.unary.op"]
mode = "run"
result = 42
*/
template<class T> struct D : T {
  int x;
  void set(D v) {
    int *p = &(T::n);
    *p = v.n;
  }
};
struct B {
  int n;
  void set(int i) { n = i; }
  template<class T> void put(T v) { n = v; }
};
int main() {
  D<B> d{{0}, 22};
  d.set(D<B>{{20}, 8});
  return d.n + d.x;
}
