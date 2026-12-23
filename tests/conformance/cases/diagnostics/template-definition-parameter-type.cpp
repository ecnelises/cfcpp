/* cf-test
purpose = "Match the declared type of the outer integral template parameter."
clauses = ["temp.mem.func","temp.param"]
mode = "diagnose"
code = "E.template.member"
*/
template <int N> struct X {
  int f();
};
template <unsigned G> int X<G>::f() { return 42; } // cf-fail
X<23> x;
