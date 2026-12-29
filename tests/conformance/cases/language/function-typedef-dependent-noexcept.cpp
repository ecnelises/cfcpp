/* cf-test
purpose = "Instantiate the exception specification of a member typedef."
clauses = ["except.spec"]
mode = "run"
result = 42
*/
template<class T> struct S {
  typedef T F(T) noexcept(sizeof(T) > 1);
};
int f(int n) noexcept { return n; }
int main() {
  S<int>::F *p = f;
  static_assert(noexcept(p(42)));
  return p(42);
}
