/* cf-test
purpose = "Reject a call that would remove volatile from the implicit object"
clauses = ["class.mfct","over.match.funcs"]
mode = "diagnose"
code = "E.overload.none"
*/
struct S {
  int f() { return 0; }
};
int main() {
  volatile S a;
  return a.f(); // cf-fail
}
