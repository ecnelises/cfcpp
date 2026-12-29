/* cf-test
purpose = "Share an independent primary between class specializations."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> class X {
  template<class U> friend int f(U);
  static constexpr int n = sizeof(T);
};
template<class U> int f(U) { return X<int>::n + X<double>::n + 30; }
int main() { return f(1); }
