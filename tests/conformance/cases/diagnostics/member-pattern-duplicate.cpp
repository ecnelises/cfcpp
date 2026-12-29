/* cf-test
purpose = "Reject a duplicate member class body."
clauses = ["temp.mem.class"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::S {
  T n;
};
template<class T> struct X<T>::S { // cf-fail
  T n;
};
int main() {
  X<int>::S s{42};
  return s.n;
}
