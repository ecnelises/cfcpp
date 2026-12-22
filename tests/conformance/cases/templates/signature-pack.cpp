/* cf-test
purpose = "A function type pattern deduces the result and the entire parameter pack"
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template <class T> struct A {};
template <class R, class... T> struct A<R(T...)> {
  static constexpr int n = sizeof...(T);
};
static_assert(A<int(int, char)>::n == 2);
int main() { return 42; }
