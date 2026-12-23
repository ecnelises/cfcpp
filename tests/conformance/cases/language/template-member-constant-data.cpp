/* cf-test
purpose = "Use a constant integral static member as a constant expression."
clauses = ["temp.static","expr.const"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static const T n;
};
template <class U> const U X<U>::n = 42;
static_assert(X<int>::n == 42);
int main() { return X<int>::n; }
