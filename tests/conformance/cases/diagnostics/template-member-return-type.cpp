/* cf-test
purpose = "Diagnose a mismatch in the return type of a member function definition."
clauses = ["temp.mem.func","dcl.fct"]
mode = "diagnose"
code = "E.sema"
*/
template <class T> struct X {
  int f();
};
template <class U> char X<U>::f() { return 1; } // cf-fail
X<int> x;
