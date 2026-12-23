/* cf-test
purpose = "Define a const call operator template with a forwarding reference."
clauses = ["temp.mem","over.call"]
mode = "run"
result = 42
*/
template <class T> struct S {
  template <class U> T operator()(U &&x) const;
};
template <class T> template <class U> T S<T>::operator()(U &&x) const {
  return T(x + 1);
}
int main() {
  S<int> s;
  return s(41);
}
