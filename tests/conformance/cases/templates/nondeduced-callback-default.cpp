/* cf-test
purpose = "Preserve an unused function pointer default."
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
template<class T> int call(T a, int (*f)(typename Id<T>::type) = inc) {
  return f(a);
}
int main() { return call(40); }
