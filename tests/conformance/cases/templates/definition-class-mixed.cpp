/* cf-test
purpose = "Keep lookup dependent with both fixed and dependent arguments."
clauses = ["temp.dep.expr", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) {
    int n = 0;
    return get(t, n);
  }
};
namespace N {
struct X {
  int n = 42;
  friend int get(X x, int i) { return x.n + i; }
};
} // namespace N
int main() { return A<N::X>{}.f({}); }
