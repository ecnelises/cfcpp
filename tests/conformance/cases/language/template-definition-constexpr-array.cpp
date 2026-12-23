/* cf-test
purpose = "Complete a constexpr array member in a sizeof expression."
clauses = ["temp.inst","dcl.array"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static constexpr T a[] = {20, 22};
};
static_assert(sizeof(X<int>::a) == sizeof(int) * 2);
int main() { return X<int>::a[0] + X<int>::a[1]; }
