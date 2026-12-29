/* cf-test
purpose = "Dispatch a qualified prefix increment."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class T> struct B {
  T n;
  B &operator++() {
    ++n;
    return *this;
  }
};
template<class T> struct D : B<T> {
  T f() {
    B<T>::operator++();
    this->n += 40;
    return this->n;
  }
};
int main() { return D<int>{{1}}.f(); }
