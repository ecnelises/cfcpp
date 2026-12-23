/* cf-test
purpose = "Ignore the implied object when comparing to a static candidate"
clauses = ["dcl.fct","over.match.funcs.general","over.ics.rank"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int f(this const S &, long) { return 42; }
  static int f(double) { return 0; }
};
int main() {
  S a;
  return a.f(1L);
}
