/* cf-test
purpose = "Hide an integer with a dependent init-capture."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) {
    int x = 1;
    return [x = t]() { return get(x); }();
  }
};
namespace N {
struct X {
  int n = 42;
  friend int get(X x) { return x.n; }
};
} // namespace N
int main() { return A<N::X>{}.f({}); }
