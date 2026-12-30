/* cf-test
purpose = "Keep a specialization available after a non-instantiating size query."
clauses = ["temp.expl.spec", "expr.sizeof"]
mode = "run"
result = 42
*/
template<class T> struct A {
  static int n;
  static int m;
};
using X = A<int>;
static_assert(sizeof(X::n) == 4);
template<> int X::n = 42;
int main() { return X::n; }
