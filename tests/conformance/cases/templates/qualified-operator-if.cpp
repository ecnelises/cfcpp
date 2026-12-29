/* cf-test
purpose = "Treat an unbraced conditional body as an expression statement."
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
    if (this->n)
      B<T>::operator=(42);
    return this->n;
  }
};
int main() { return D<int>{{1}}.f(); }
