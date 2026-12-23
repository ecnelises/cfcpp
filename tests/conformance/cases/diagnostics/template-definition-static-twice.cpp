/* cf-test
purpose = "Reject multiple definitions of a static data member of a class template."
clauses = ["temp.static","basic.def.odr"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
template <class T> struct X {
  static int n;
};
template <class T> int X<T>::n = 1;
template <class T> int X<T>::n = 2; // cf-fail
X<int> x;
