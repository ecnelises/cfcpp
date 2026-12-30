/* cf-test
purpose = "Reject user conversion during structural pointer deduction."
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
template<class T> int call(T a, int (*f)(T)) { return f(a); }
int main() { return call(40, Op{}); } // cf-fail
