/* cf-test
purpose = "Use an exception condition fixed by the enclosing class."
clauses = ["temp.friend", "except.spec"]
mode = "run"
result = 42
*/
template<class T> struct X {
  template<class U> friend int f(X, U) noexcept(sizeof(T) > 1);
  static constexpr int n = 42;
};
template<class U> int f(X<int>, U) noexcept { return 42; }
int main() { return f(X<int>{}, 1); }
