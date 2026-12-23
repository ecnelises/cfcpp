/* cf-test
purpose = "Leave mutually incomparable const and volatile object qualifications tied"
clauses = ["dcl.fct","over.ics.rank"]
mode = "diagnose"
code = "E.overload.ambiguous"
years = [23,26]
*/
struct S {
  int f(this volatile S &) { return 42; }
  int f(this const S &) { return 0; }
};
int main() {
  S a;
  return a.f(); // cf-fail
}
