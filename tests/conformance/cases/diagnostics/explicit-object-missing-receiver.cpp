/* cf-test
purpose = "Do not substitute an ordinary argument for the required object expression"
clauses = ["dcl.fct","over.match.funcs"]
mode = "diagnose"
code = "E.overload.none"
years = [23,26]
*/
struct S {
  int f(this S &s) { return 1; }
};
int main() {
  S s;
  return S::f(s); // cf-fail
}
