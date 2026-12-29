/* cf-test
purpose = "Use a separate template-id in the assignment parameter."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class T> struct R {
  T n;
};
template<class T> struct B {
  T n;
  B &operator=(R<T> r) {
    n = r.n;
    return *this;
  }
};
template<class T> struct D : B<T> {
  void f(R<T> r) { B<T>::operator=(r); }
};
int main() {
  D<int> d{};
  d.f({42});
  return d.n;
}
