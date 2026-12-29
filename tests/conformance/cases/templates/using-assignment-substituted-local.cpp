/* cf-test
purpose = "Qualify a call on a locally constructed dependent object."
clauses = ["temp.dep"]
mode = "run"
result = 42
*/
template<class T> struct D : T {
  int x;
  void set(D v) {
    T b{};
    b.T::set(20);
    this->n = b.n;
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
