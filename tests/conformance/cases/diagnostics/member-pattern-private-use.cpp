/* cf-test
purpose = "Preserve the private access of the original member declaration."
clauses = ["class.nest"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T> class X {
  struct S;
};
template<class T> struct X<T>::S {
  T n;
};
int main() {
  X<int>::S s{42}; // cf-fail
  return s.n;
}
