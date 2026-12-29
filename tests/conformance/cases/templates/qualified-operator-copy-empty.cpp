/* cf-test
purpose = "Skip the assignment at runtime if the constructor condition is false."
clauses = ["stmt.ambig", "class.copy.ctor"]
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
  D(int n) : B<T>{n} {}
  D(const D &rhs) : B<T>{0} {
    if (rhs.n)
      B<T>::operator=(rhs);
  }
};
int main() {
  D<int> a{0};
  D<int> b{a};
  return b.n + 42;
}
