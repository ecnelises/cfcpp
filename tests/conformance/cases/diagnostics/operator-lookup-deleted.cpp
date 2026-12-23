/* cf-test
purpose = "Select the best non-member even when it has been deleted."
clauses = ["over.match.oper","dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct X {
  int operator+(long) const { return 1; }
};
int operator+(const X &, int) = delete;
int main() {
  X x;
  return x + 1; // cf-fail
}
