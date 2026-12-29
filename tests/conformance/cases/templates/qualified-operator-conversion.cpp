/* cf-test
purpose = "Recognize a qualified conversion-function-id with a dependent type."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class T> struct B {
  T n;
  operator T() { return n; }
};
template<class T> struct D : B<T> {
  T f() {
    B<T>::operator T();
    this->n += 41;
    return this->n;
  }
};
int main() { return D<int>{{1}}.f(); }
