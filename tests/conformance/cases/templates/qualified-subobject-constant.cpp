/* cf-test
purpose = "Evaluate a dependent base field update in a constant expression."
clauses = ["temp.dep.type", "expr.const"]
mode = "run"
result = 42
*/
template<class T> struct D : T {
  int x;
  constexpr void set(D v) { T::n = v.n; }
};
struct B {
  int n;
  void set(int i) { n = i; }
  template<class T> void put(T v) { n = v; }
};
constexpr int val() {
  D<B> d{{0}, 22};
  d.set(D<B>{{20}, 8});
  return d.n + d.x;
}
static_assert(val() == 42);
int main() { return val(); }
