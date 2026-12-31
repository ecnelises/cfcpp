/* cf-test
purpose = "Hide an integer with a dependent lambda parameter."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) {
    int n = 42;
    return [](T n) { return get(n); }(t);
  }
};
namespace N {
struct X {
  int n = 42;
  friend int get(X x) { return x.n; }
};
} // namespace N
int main() { return A<N::X>{}.f({}); }
