/* cf-test
purpose = "Handle adjacent template closers before the scope operator."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class T> struct V {};
template<class T> struct B {
  int n;
  void operator()(int x) { n = x; }
};
template<class T> struct D : B<V<T>> {
  void f() { B<V<T>>::operator()(42); }
};
int main() {
  D<int> d{};
  d.f();
  return d.n;
}
