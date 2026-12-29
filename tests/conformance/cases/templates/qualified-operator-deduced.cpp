/* cf-test
purpose = "Deduce a qualified operator template in an expression statement."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class T> struct B {
  T n;
  template<class U> void operator-=(U v) { n -= v; }
};
template<class T> struct D : B<T> {
  T f() {
    B<T>::operator-=(-41);
    return this->n;
  }
};
int main() { return D<int>{{1}}.f(); }
