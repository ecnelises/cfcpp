/* cf-test
purpose = "Defer a dependent parameter to hidden-friend lookup."
clauses = ["temp.dep.expr", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) { return get(t); }
};
namespace N {
struct X {
  int n = 42;
  friend int get(X x) { return x.n; }
};
} // namespace N
int main() { return A<N::X>{}.f({}); }
