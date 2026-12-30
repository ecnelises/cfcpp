/* cf-test
purpose = "Reject a changed exception specification."
clauses = ["temp.expl.spec", "except.spec"]
mode = "diagnose"
code = "E.except.spec"
*/
template<class T> struct A {
  int operator*() { return 0; }
};
template<> int A<int>::operator*() noexcept { return 42; } // cf-fail
int main() { return 42; }
