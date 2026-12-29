/* cf-test
purpose = "Preserve dependence through a class typedef."
clauses = ["temp.alias"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> struct A {
  typedef T V;
  int f(V) { return 42; } // cf-fail
};
int main() { return A<void>{}.f(); }
