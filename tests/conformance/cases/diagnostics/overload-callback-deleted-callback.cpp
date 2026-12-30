/* cf-test
purpose = "Reject a deleted function selected by the inner parameter type."
clauses = ["over.ics.rank", "over.over", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
int f(int) = delete;
void f();
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
int g(C);
int main() { return g(f); } // cf-fail
