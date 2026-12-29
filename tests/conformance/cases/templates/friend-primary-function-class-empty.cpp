/* cf-test
purpose = "Match an explicitly empty class argument list."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class... T> class X {
  template<class U> friend int f(X, U);
  static constexpr int n = 42;
};
template<class U> int f(X<>, U) { return X<>::n; }
int main() { return f(X<>{}, 1); }
