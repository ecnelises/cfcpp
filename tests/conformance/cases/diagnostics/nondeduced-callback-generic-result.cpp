/* cf-test
purpose = "Check the instantiated generic lambda's result type."
clauses = ["temp.deduct.type"]
mode = "diagnose"
code = "E.lambda.convert"
*/
template<class T> struct Id {
  using type = T;
};
using Fn = int (*)(int);
int inc(int x) { return x + 2; }
struct Op {
  operator Fn() const { return inc; }
};
template<class T> int call(T a, int (*f)(typename Id<T>::type)) { return f(a); }
int main() {
  return call(40, [](auto v) { return long(v + 2); }); // cf-fail
}
