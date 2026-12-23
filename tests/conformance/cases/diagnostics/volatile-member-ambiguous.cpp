/* cf-test
purpose = "Leave overloads with incomparable const and volatile qualifications tied"
clauses = ["class.mfct","over.ics.rank"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct S {
  int f() volatile { return 0; }
  int f() const { return 1; }
};
int main() {
  S a;
  return a.f(); // cf-fail
}
