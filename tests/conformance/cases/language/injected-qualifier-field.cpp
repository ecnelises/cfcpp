/* cf-test
purpose = "Use the implicit object or an unevaluated qualified field after a base template-id."
clauses = ["basic.lookup.qual", "expr.prim.id.qual", "expr.sizeof"]
mode = "run"
result = 42
*/
template <class T> struct Base {
  T n;
};
template <class T> struct Derived : Base<T> {
  int get() { return Base<T>::n; }
};
static_assert(sizeof(Base<int>::n) == sizeof(int));
int main() {
  Derived<int> d{};
  d.n = 42;
  return d.get();
}
