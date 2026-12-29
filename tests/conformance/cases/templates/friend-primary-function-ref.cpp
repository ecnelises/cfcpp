/* cf-test
purpose = "Substitute into a const reference."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> class X {
  template<class U> friend int f(T const &, U);
  static constexpr int n = 42;
};
template<class U> int f(int const &, U) { return X<int>::n; }
int main() {
  int i;
  return f(i, 1);
}
