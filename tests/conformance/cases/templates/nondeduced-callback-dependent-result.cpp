/* cf-test
purpose = "Accept a conversion to a callback with a dependent result."
clauses = ["temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> struct Id {
  using type = T;
};
using Fn = int (*)(int);
int inc(int x) { return x + 2; }
struct Op {
  operator Fn() const { return inc; }
};
template<class T> int call(T a, typename Id<T>::type (*f)(int)) { return f(a); }
int main() { return call(40, Op{}); }
