/* cf-test
purpose = "Reject a method absent from the nested class body."
clauses = ["class.nest"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::S {
  int x;
};
template<class T> int X<T>::S::f() { return 42; } // cf-fail
int main() { return 42; }
