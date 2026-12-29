/* cf-test
purpose = "Continue through a member selection after a qualified operator call."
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
  B &operator+=(T value) {
    n += value;
    return *this;
  }
};
template<class T> struct D : B<T> {
  T f() {
    B<T>::operator=(1).operator+=(41);
    return this->n;
  }
};
int main() { return D<int>{{1}}.f(); }
