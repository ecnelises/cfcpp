/* cf-test
purpose = "Resolve a qualified call through another derived instance."
clauses = ["temp.dep"]
mode = "run"
result = 42
*/
template<class T> struct D : T {
  int x;
  void set(D v) {
    v.T::set(20);
    this->n = v.n;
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
