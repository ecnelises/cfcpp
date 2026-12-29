/* cf-test
purpose = "Retain the compound assignment operator as part of the name."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class T> struct B {
  T n;
  B &operator+=(T value) {
    n += value;
    return *this;
  }
};
template<class T> struct D : B<T> {
  T f() {
    B<T>::operator+=(41);
    return this->n;
  }
};
int main() { return D<int>{{1}}.f(); }
