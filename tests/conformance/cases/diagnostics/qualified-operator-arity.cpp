/* cf-test
purpose = "Reject an extra argument after parsing the complete assignment operator-id."
clauses = ["stmt.ambig", "over.match"]
mode = "diagnose"
code = "E.overload.none"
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
    B<T>::operator=(1, 2); // cf-fail
    return this->n;
  }
};
int main() { return D<int>{{1}}.f(); }
