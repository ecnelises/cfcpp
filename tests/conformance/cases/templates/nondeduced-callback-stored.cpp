/* cf-test
purpose = "Convert a named closure to the substituted pointer type."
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
  auto g = [](const V *p) { return p->n; };
  return call(&v, g);
}
