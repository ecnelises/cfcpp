/* cf-test
purpose = "Substitute the enclosing partial specialization in the friend type."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> class X;
template<class T> class X<T *> {
  template<class U> friend int f(X, U);
  static constexpr int n = 42;
};
template<class U> int f(X<int *>, U) { return X<int *>::n; }
int main() { return f(X<int *>{}, 2); }
