/* cf-test
purpose = "Preserve dependence through two member aliases."
clauses = ["temp.alias"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> struct A {
  using VA = T;
  using VB = VA;
  int f(VB) { return 42; } // cf-fail
};
int main() { return A<void>{}.f(); }
