/* cf-test
purpose = "Preserve a generic parameter for hidden-friend lookup."
clauses = ["expr.prim.lambda.capture", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) {
    return [](auto y) { return get(y); }(t);
  }
};
namespace N {
struct X {
  int n = 42;
  friend int get(X x) { return x.n; }
};
} // namespace N
int main() { return A<N::X>{}.f({}); }
