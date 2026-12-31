/* cf-test
purpose = "Check a dependent branch without instantiating the discarded call."
clauses = ["temp.dep.expr", "stmt.if"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) {
    if constexpr (sizeof(T) > 0)
      return get(t);
    else
      return missing(t);
  }
};
namespace N {
struct X {
  int n = 42;
  friend int get(X x) { return x.n; }
};
} // namespace N
int main() { return A<N::X>{}.f({}); }
