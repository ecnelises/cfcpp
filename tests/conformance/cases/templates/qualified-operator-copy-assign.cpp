/* cf-test
purpose = "Delegate to the base from a copy assignment operator."
clauses = ["stmt.ambig", "class.copy.assign"]
mode = "run"
result = 42
*/
template<class T> struct B {
  int n;
  B &operator=(const B &v) {
    n = v.n;
    return *this;
  }
};
template<class T> struct D : B<T> {
  D &operator=(const D &rhs) {
    B<T>::operator=(rhs);
    return *this;
  }
};
int main() {
  D<int> a{{42}}, b{{1}};
  b = a;
  return b.n;
}
