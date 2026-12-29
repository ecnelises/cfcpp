/* cf-test
purpose = "Parse the call before an if condition."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class T> struct B {
  T n;
  B &operator=(T value) {
    n = value;
    return *this;
  }
};
template<class T> struct D : B<T> {
  T f() {
    if (B<T>::operator=(42); this->n != 42)
      return 1;
    return this->n;
  }
};
int main() { return D<int>{{1}}.f(); }
