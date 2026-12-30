/* cf-test
purpose = "A non-deduced result leaves a deducible parameter active."
clauses = ["temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> struct Id {
  using type = T;
};
using Fn = int (*)(int);
int inc(int x) { return x + 2; }
struct Op {
  operator Fn() const { return inc; }
};
template<class T> int call(T a, typename Id<T>::type (*f)(T)) { return f(a); }
int main() {
  return call(40, [](int n) { return n + 2; }); // cf-fail
}
