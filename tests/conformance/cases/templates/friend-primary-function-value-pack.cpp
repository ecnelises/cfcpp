/* cf-test
purpose = "Match a specialization named with a pack of integral values."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<int... T> class X {
  template<class U> friend int f(X, U);
  static constexpr int n = 42;
};
template<class U> int f(X<2, 4>, U) { return X<2, 4>::n; }
int main() { return f(X<2, 4>{}, 1); }
