/* cf-test
purpose = "Preserve the class argument through a local alias."
clauses = ["temp.dep.expr"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) {
    using I = T;
    I y = t;
    return get(y);
  }
};
namespace N {
struct X {
  int n = 42;
  friend int get(X x) { return x.n; }
};
} // namespace N
int main() { return A<N::X>{}.f({}); }
