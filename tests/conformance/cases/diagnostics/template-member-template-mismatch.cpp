/* cf-test
purpose = "Check the parameter type of a member function template definition."
clauses = ["temp.mem"]
mode = "diagnose"
code = "E.member.definition"
*/
template <class T> struct X {
  template <class U> void f(U);
};
template <class T> template <class U> void X<T>::f(U *) {} // cf-fail
X<int> x;
