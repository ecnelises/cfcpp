/* cf-test
purpose = "Preserve a type selected through a dependent nested alias."
clauses = ["temp.dep.expr"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) {
    using I = typename T::type;
    I y = t;
    return get(y);
  }
};
namespace N {
struct X {
  using type = X;
  int n = 42;
  friend int get(X x) { return x.n; }
};
} // namespace N
int main() { return A<N::X>{}.f({}); }
