/* cf-test
purpose = "A base qualifier alone cannot supply the implicit object."
clauses = ["stmt.ambig", "over.match"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> struct B {
  T n;
  void operator()(T x) { n = x; }
};
int main() {
  B<int>::operator()(42); // cf-fail
  return 42;
}
