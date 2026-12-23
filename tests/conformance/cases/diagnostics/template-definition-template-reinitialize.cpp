/* cf-test
purpose = "Prohibit a second initializer after an in-class integral initializer."
clauses = ["temp.static","class.static.data"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
template <class T> struct X {
  static const T n = 42;
};
template <class T> const T X<T>::n = 21; // cf-fail
X<int> x;
