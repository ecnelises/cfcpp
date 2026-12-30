/* cf-test
purpose = "Convert a generic lambda after substituting an alias."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> struct Id {
  using type = T;
};
template<class T> using I = typename Id<T>::type;
struct V {
  int n;
};
V v{42};
template<class T> int call(T *a, int (*f)(const I<T> *)) { return f(a); }
int main() {
  return call(&v, [](auto p) { return p->n; });
}
