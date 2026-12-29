/* cf-test
purpose = "Resolve the injected name of a base declared after the template definition."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class T> struct D : T {
  int x;
  void set(D v) { this->B::set(20); }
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
