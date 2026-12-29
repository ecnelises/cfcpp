/* cf-test
purpose = "Keep a call operator-id separate from the following call."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class T> struct B {
  T n;
  void operator()(T value) { n = value; }
};
template<class T> struct D : B<T> {
  T f() {
    B<T>::operator()(42);
    return this->n;
  }
};
int main() { return D<int>{{1}}.f(); }
