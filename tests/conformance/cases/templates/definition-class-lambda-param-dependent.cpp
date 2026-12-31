/* cf-test
purpose = "Associate the enclosing class argument through a lambda parameter."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) {
    return [](T x) { return get(x); }(t);
  }
};
namespace N {
struct X {
  int n = 42;
  friend int get(X x) { return x.n; }
};
} // namespace N
int main() { return A<N::X>{}.f({}); }
