/* cf-test
purpose = "Follow an inner function pointer in a non-deduced parameter type."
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
template<class T> int call(T a, int (*f)(int (*)(typename Id<T>::type))) {
  return f(inc);
}
int main() {
  return call(40, [](int (*p)(int)) { return p(40); });
}
