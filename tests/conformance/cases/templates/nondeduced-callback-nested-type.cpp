/* cf-test
purpose = "Convert a noncapturing lambda after a nested type is substituted."
clauses = ["temp.deduct.type", "expr.prim.lambda.closure"]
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
  return call(&v, [](const V *p) { return p->n; });
}
