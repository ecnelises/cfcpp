/* cf-test
purpose = "Diagnose a selected deleted conversion."
clauses = ["temp.deduct.call"]
mode = "diagnose"
code = "E.overload.deleted"
*/
template<class T> struct Id {
  using type = T;
};
using Fn = int (*)(int);
int inc(int x) { return x + 2; }
struct Op {
  operator Fn() const = delete;
};
template<class T> int call(T a, int (*f)(typename Id<T>::type)) { return f(a); }
int main() { return call(40, Op{}); } // cf-fail
