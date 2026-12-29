/* cf-test
purpose = "Name a late base field through its injected class name."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class T> struct D : T {
  int x;
  void set(D v) { this->B::n = v.n; }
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
