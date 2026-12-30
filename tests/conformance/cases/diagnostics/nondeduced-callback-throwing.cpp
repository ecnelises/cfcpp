/* cf-test
purpose = "Reject a potentially throwing closure for a nonthrowing target."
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
template<class T>
int call(T *a, int (*f)(const typename Id<T>::type *) noexcept) {
  return f(a);
}
int main() {
  return call(&v, [](const V *p) { return p->n; }); // cf-fail
}
