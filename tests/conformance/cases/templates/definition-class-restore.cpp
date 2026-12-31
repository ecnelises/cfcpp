/* cf-test
purpose = "Restore a dependent declaration at block exit."
clauses = ["temp.dep.expr", "basic.scope.block"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) {
    T x = t;
    {
      int x = 0;
    }
    return get(x);
  }
};
namespace N {
struct X {
  int n = 42;
  friend int get(X x) { return x.n; }
};
} // namespace N
int main() { return A<N::X>{}.f({}); }
