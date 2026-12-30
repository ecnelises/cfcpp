/* cf-test
purpose = "Read a default member initializer in a static assertion."
clauses = ["temp.inst", "expr.const"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int n = sizeof(T) + 38;
};
template<class T> constexpr A<T> x;
static_assert(x<int>.n == 42);
int main() { return 42; }
