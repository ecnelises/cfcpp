/* cf-test
purpose = "Preserve dependence through two successive closures."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) {
    return [t] { return [t] { return get(t); }(); }();
  }
};
namespace N {
struct X {
  int n = 42;
  friend int get(X x) { return x.n; }
};
} // namespace N
int main() { return A<N::X>{}.f({}); }
