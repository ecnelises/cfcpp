/* cf-test
purpose = "Supply the substituted return and parameter types to a generic lambda."
clauses = ["temp.deduct.type"]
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
template<class T>
int call(T a, typename Id<T>::type (*f)(typename Id<T>::type)) {
  return f(a);
}
int main() {
  return call(40, [](auto n) { return n + 2; });
}
