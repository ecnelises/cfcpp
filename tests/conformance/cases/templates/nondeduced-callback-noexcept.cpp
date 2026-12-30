/* cf-test
purpose = "Match an explicit nonthrowing signature after substitution."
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
template<class T> int call(T a, int (*f)(typename Id<T>::type) noexcept) {
  return f(a);
}
int main() {
  return call(40, [](int n) noexcept { return n + 2; });
}
