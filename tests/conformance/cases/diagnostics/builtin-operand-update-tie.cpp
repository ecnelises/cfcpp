/* cf-test
purpose = "Reject equally good conversions to distinct mutable references."
clauses = ["over.built"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct C {
  int n = 41;
  long i = 41;
  operator int &() { return n; }
  operator long &() { return i; }
};
int main() {
  C c;
  return ++c; // cf-fail
}
