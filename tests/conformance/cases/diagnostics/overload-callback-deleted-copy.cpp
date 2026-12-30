/* cf-test
purpose = "Reject a deleted constructor selected for an overloaded address."
clauses = ["over.ics.rank", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
int f(int n) { return n + 1; }
void f();
struct C {
  C(int (*)(int)) = delete;
};
int main() {
  C c = &f; // cf-fail
  return 0;
}
