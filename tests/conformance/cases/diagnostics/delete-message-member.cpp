/* cf-test
purpose = "Reject an overload selected by pointer to member target type"
clauses = ["dcl.fct.def.delete","over.over"]
mode = "diagnose"
code = "E.member.address"
years = [26]
*/
struct S {
  void g(int) = delete("bad");
  void g(double);
};
void (S::*p)(int) = &S::g; // cf-fail
