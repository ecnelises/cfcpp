/* cf-test
purpose = "Reject a generic closure in a deducible function pointer pattern."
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
  return call(&v, [](auto p) { return p->n; }); // cf-fail
}
