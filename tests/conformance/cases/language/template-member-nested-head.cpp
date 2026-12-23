/* cf-test
purpose = "Bind both template heads of an out-of-class member template."
clauses = ["temp.mem"]
mode = "run"
result = 42
*/
template <class T> struct S {
  template <class U> T f(U x) const;
};
template <class T> template <class U> T S<T>::f(U x) const { return T(x + 1); }
int main() {
  S<int> s;
  return s.f(41);
}
