/* cf-test
purpose = "Parse the call in a for-loop initializer."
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
    for (B<T>::operator=(42); false;)
      ;
    return this->n;
  }
};
int main() { return D<int>{{1}}.f(); }
