/* cf-test
purpose = "Use a dependent static integral constant in a static assertion."
clauses = ["temp.static","expr.const"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static const int n;
};
template <class T> const int X<T>::n = T::val;
struct Good {
  static constexpr int val = 42;
};
static_assert(X<Good>::n == 42);
int main() { return X<Good>::n; }
