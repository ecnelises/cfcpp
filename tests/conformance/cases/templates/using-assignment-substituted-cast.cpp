/* cf-test
purpose = "Assign through an explicit cast to the substituted base."
clauses = ["temp.dep"]
mode = "run"
result = 42
*/
template<class T> struct D : T {
  int x;
  void set(D v) { static_cast<T &>(*this) = v; }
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
