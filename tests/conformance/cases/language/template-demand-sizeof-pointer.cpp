/* cf-test
purpose = "Taking the size of a pointer leaves the primary class uninstantiated."
clauses = ["temp.inst","expr.sizeof"]
mode = "run"
result = 42
*/
template <class T> struct A {
  static_assert(sizeof(T) > 8);
};
using X = A<int>;
static_assert(sizeof(X *) == sizeof(void *));
int main() { return 42; }
