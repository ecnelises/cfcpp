/* cf-test
purpose = "Keep a deducible sibling parameter in the signature."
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
template<class T> int call(T a, int (*f)(T, typename Id<T>::type)) {
  return f(a, 2);
}
int main() {
  return call(40, [](int i, int j) { return i + j; }); // cf-fail
}
