/* cf-test
purpose = "Order a constrained constructor, a by-value guide and a forwarding guide."
clauses = ["temp.func.order", "temp.constr.order", "over.match.class.deduct"]
mode = "run"
result = 42
*/
template <class T> struct A {};
template <class T, class U = int> struct B {
  int value = sizeof(T);
  B(const A<T> &)
    requires(sizeof(U) > 0)
  {}
  template <class V> B(const A<V> &) {}
};
template <class T> B(A<T>) -> B<long long>;
template <class T> B(T &&) -> B<char>;
int main() {
  A<int> a;
  B b(a);
  return 34 + b.value;
}
