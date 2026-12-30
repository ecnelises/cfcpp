/* cf-test
purpose = "Permit a nonthrowing callable to convert to the substituted pointer."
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
  return call(&v, [](const V *p) noexcept { return p->n; });
}
