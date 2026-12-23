/* cf-test
purpose = "Resolve the exception specification when forming a pointer to member."
clauses = ["temp.inst","except.spec"]
mode = "diagnose"
code = "E.lookup.name"
*/
template <class T> struct X {
  int f() noexcept(T::missing); // cf-fail
};
auto p = &X<int>::f;
