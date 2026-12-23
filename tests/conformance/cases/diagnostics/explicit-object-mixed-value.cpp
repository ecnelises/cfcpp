/* cf-test
purpose = "Do not rank a by-value object above a const implicit object"
clauses = ["dcl.fct","over.ics.rank"]
mode = "diagnose"
code = "E.overload.ambiguous"
years = [23,26]
*/
struct S {
  int f(this S) { return 0; }
  int f() const { return 1; }
};
int main() {
  S a;
  return a.f(); // cf-fail
}
