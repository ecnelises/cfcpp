/* cf-test
purpose = "Use an explicitly fixed template argument."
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
  return call<V>(&v, [](const V *p) { return p->n; });
}
