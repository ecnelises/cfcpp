/* cf-test
purpose = "Reject a template head not matching the named class specialization."
clauses = ["temp.mem.func","temp.param"]
mode = "diagnose"
code = "E.template.member"
*/
template <class T> struct X {
  int f();
};
template <class T> int X<int>::f() { return 42; } // cf-fail
