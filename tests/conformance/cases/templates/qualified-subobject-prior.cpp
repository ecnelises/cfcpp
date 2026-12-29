/* cf-test
purpose = "Resolve an already declared injected base type."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
struct B {
  int n;
  void set(int i) { n = i; }
  template<class T> void put(T v) { n = v; }
};
template<class T> struct D : T {
  int x;
  void set(D v) { this->B::set(20); }
};
int main() {
  D<B> d{{0}, 22};
  d.set(D<B>{{20}, 8});
  return d.n + d.x;
}
