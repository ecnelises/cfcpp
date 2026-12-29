/* cf-test
purpose = "Leave an explicit template-id dependent on the inner head."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> class X {
  template<class U> friend int f(X<U>, T);
  static constexpr int n = 42;
};
template<class U> int f(X<U>, int) { return X<int>::n; }
int main() { return f(X<char>{}, 1); }
