/* cf-test
purpose = "Match a namespace definition naming a fixed class specialization."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> class X {
  template<class U> friend int f(X, U);
  static constexpr int n = sizeof(T);
};
template<class U> int f(X<int>, U) { return X<int>::n + 38; }
int main() { return f(X<int>{}, 1); }
