/* cf-test
purpose = "A fixed parameter type in a function pattern is not a wildcard"
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template <class T> struct A {
  static constexpr int n = 0;
};
template <class T> struct A<T(int)> {
  static constexpr int n = 1;
};
static_assert(A<int(int)>::n == 1);
static_assert(A<int(long)>::n == 0);
static_assert(A<int>::n == 0);
int main() { return 42; }
