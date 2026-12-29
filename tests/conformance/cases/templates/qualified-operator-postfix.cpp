/* cf-test
purpose = "Dispatch a qualified postfix increment."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class T> struct B {
  T n;
  B &operator++(int) {
    ++n;
    return *this;
  }
};
template<class T> struct D : B<T> {
  T f() {
    B<T>::operator++(0);
    this->n += 40;
    return this->n;
  }
};
int main() { return D<int>{{1}}.f(); }
