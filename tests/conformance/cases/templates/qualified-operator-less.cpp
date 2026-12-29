/* cf-test
purpose = "An operator less-than sign is not a template argument opener."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class T> struct B {
  T n;
  bool operator<(T v) { return n < v; }
};
template<class T> struct D : B<T> {
  T f() {
    B<T>::operator<(2);
    this->n += 41;
    return this->n;
  }
};
int main() { return D<int>{{1}}.f(); }
