/* cf-test
purpose = "Reject a closure whose signature does not match the substituted type."
clauses = ["temp.deduct.type"]
mode = "diagnose"
code = "E.overload.none"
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
  return call(&v, [](const int *p) { return *p; }); // cf-fail
}
