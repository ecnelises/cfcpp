/* cf-test
purpose = "Hide an integer with a dependent declaration in a block."
clauses = ["temp.dep.expr", "basic.scope.block"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) {
    int x = 0;
    {
      T x = t;
      return get(x);
    }
  }
};
namespace N {
struct X {
  int n = 42;
  friend int get(X x) { return x.n; }
};
} // namespace N
int main() { return A<N::X>{}.f({}); }
