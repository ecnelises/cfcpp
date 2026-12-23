/* cf-test
purpose = "Reject a second definition of a member already defined inside its class."
clauses = ["temp.mem.func","basic.def.odr"]
mode = "diagnose"
code = "E.sema"
*/
template <class T> struct X {
  int f() { return 2; }
};
template <class U> int X<U>::f() { return 1; } // cf-fail
X<int> x;
