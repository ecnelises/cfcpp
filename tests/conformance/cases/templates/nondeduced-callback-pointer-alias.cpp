/* cf-test
purpose = "Apply a conversion to an alias of the entire pointer type."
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
template<class T> using P = int (*)(typename Id<T>::type);
template<class T> int call(T a, P<T> f) { return f(a); }
int main() { return call(40, Op{}); }
