/* cf-test
purpose = "Substitute a pointer type for an outer parameter."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> class X {
  template<class U> friend int f(T, U);
  static constexpr int n = 42;
};
template<class U> int f(int *, U) { return X<int *>::n; }
int main() {
  int i;
  return f(&i, 1);
}
