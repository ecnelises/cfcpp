/* cf-test
purpose = "Match an explicit template-id with its implicit class type."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<int N> class X {
  template<class U> friend int f(X, U);
  static constexpr int val = N;
};
template<class U> int f(X<42>, U) { return X<42>::val; }
int main() { return f(X<42>{}, 1); }
