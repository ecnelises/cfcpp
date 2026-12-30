/* cf-test
purpose = "Recognize a decltype operand as a non-deduced context."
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
template<class T> int call(T a, int (*f)(decltype(T()))) { return f(a); }
int main() {
  return call(40, [](int n) { return n + 2; });
}
