/* cf-test
purpose = "Reject two definitions of the same explicit specialization."
clauses = ["basic.def.odr","temp.expl.spec"]
mode = "diagnose"
code = "E.template.redecl"
*/
template <class T> struct X {};
template <> struct X<int> {
  int k;
};
template <> struct X<int> { // cf-fail
  int v;
};
