/* cf-test
purpose = "Find a static member of a type introduced after definition."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class T> struct D : T {
  int x;
  void set(D v) { T::n = T::value; }
};
struct B {
  static constexpr int value = 20;
  int n;
  void set(int i) { n = i; }
  template<class T> void put(T v) { n = v; }
};
int main() {
  D<B> d{{0}, 22};
  d.set(D<B>{{20}, 8});
  return d.n + d.x;
}
