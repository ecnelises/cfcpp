/* cf-test
purpose = "Deduce the template parameter from an argument following the conversion."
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
template<class T> int call(int (*f)(typename Id<T>::type), T a) { return f(a); }
int main() { return call(Op{}, 40); }
