/* cf-test
purpose = "Keep both tokens of a subscript operator-id."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class T> struct B {
  T n;
  T &operator[](int) { return n; }
};
template<class T> struct D : B<T> {
  T f() {
    B<T>::operator[](1) = 42;
    return this->n;
  }
};
int main() { return D<int>{{1}}.f(); }
