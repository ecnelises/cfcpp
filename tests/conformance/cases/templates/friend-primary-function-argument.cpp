/* cf-test
purpose = "Substitute a class template argument in a parameter type."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> class X {
  template<class U> friend int f(T, U);
  static constexpr int n = 42;
};
template<class U> int f(int, U) { return X<int>::n; }
int main() { return f(5, 1); }
