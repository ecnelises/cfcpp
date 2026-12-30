/* cf-test
purpose = "Reject a stateful lambda even when pointer deduction is deferred."
clauses = ["temp.deduct.type"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> struct Id {
  using type = T;
};
struct V {
  int n;
};
V v{42};
template<class T> int call(T *a, int (*f)(const typename Id<T>::type *)) {
  return f(a);
}
int main() {
  int n = 42;
  return call(&v, [n](const V *p) { return n; }); // cf-fail
}
