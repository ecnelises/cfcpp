/* cf-test
purpose = "Diagnose the deleted converting constructor after outer selection."
clauses = ["over.ics.rank", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
int f(int n) { return n + 1; }
void f();
struct C {
  C(int (*)(int)) = delete;
};
int g(C);
int main() { return g(f); } // cf-fail
