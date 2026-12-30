/* cf-test
purpose = "Convert a generic lambda using the substituted target signature."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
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
  return call(&v, [](auto p) { return p->n; });
}
