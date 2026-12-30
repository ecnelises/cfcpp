/* cf-test
purpose = "A directly deducible parameter cannot use a closure conversion during deduction."
clauses = ["temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
struct V {
  int n;
};
V v{42};
template<class T> int call(T *a, int (*f)(const T *)) { return f(a); }
int main() {
  return call(&v, [](const V *p) { return p->n; }); // cf-fail
}
