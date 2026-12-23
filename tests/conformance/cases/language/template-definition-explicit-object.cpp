/* cf-test
purpose = "Deduce the explicit object of a separately defined member template."
clauses = ["temp.mem","dcl.fct"]
mode = "run"
result = 42
years = [23,26]
*/
template <class T> struct X {
  T n;
  template <class Self> T f(this Self &&s);
};
template <class T> template <class Self> T X<T>::f(this Self &&s) {
  return s.n;
}
int main() { return X<int>{42}.f(); }
