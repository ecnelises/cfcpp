/* cf-test
purpose = "Use the member value in a constexpr function and a static assertion."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct X {
  int n;
  constexpr X() : n(42) {}
};
template<class T> constexpr T x;
template<class T> constexpr int get() { return x<T>.n; }
static_assert(get<X>() == 42);
int main() { return get<X>(); }
