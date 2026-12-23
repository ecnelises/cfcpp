/* cf-test
purpose = "Empty scalar lists give identity conversions of equal rank"
clauses = ["over.ics.list","over.ics.rank"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
int f(int);
int f(long);
int main() {
  return f({}); // cf-fail
}
