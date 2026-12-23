/* cf-test
purpose = "Reject a definition outside an enclosing namespace of the class."
clauses = ["temp.mem.func"]
mode = "diagnose"
code = "E.template.scope"
*/
namespace A {
template <class T> struct X {
  int f();
};
} // namespace A
namespace B {
template <class T> int A::X<T>::f() { return 1; } // cf-fail
} // namespace B
