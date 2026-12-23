/* cf-test
purpose = "Deduce the conversion type of a separately defined member template."
clauses = ["temp.mem","class.conv.fct"]
mode = "run"
result = 42
*/
template <class T> struct S {
  T n;
  template <class U> operator U() const;
};
template <class T> template <class U> S<T>::operator U() const { return U(n); }
int main() { return int(S<short>{42}); }
