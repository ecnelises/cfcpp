/* cf-test
purpose = "Require some independent source for the template argument."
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
template<class T> int call(int (*f)(const typename Id<T>::type *)) {
  return 42;
}
int main() {
  return call([](const V *p) { return p->n; }); // cf-fail
}
