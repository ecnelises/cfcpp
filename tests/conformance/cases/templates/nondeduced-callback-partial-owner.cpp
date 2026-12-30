/* cf-test
purpose = "Resolve the nested type through a partial specialization."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> struct Val;
template<class T> struct Val<T *> {
  using type = T;
};
struct V {
  int n;
};
V v{42};
template<class T> int call(T a, int (*f)(const typename Val<T>::type *)) {
  return f(a);
}
int main() {
  return call(&v, [](const V *p) { return p->n; });
}
