/* cf-test
purpose = "Diagnose incompatible exception specifications on an external definition."
clauses = ["temp.mem.func","except.spec"]
mode = "diagnose"
code = "E.except.spec"
*/
template <class T> struct X {
  int f() noexcept;
};
template <class T> int X<T>::f() { return 42; } // cf-fail
X<int> x;
