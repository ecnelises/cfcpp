/* cf-test
purpose = "Convert nullptr to a substituted function pointer."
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
template<class T> int call(T a, int (*f)(typename Id<T>::type)) {
  return !f ? a + 2 : 0;
}
int main() { return call(40, nullptr); }
