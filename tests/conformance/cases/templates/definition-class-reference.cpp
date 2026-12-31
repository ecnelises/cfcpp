/* cf-test
purpose = "Associate a class through a local reference."
clauses = ["temp.dep.expr"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) {
    T &x = t;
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
