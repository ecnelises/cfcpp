/* cf-test
purpose = "Const alone cannot accommodate a volatile implicit object"
clauses = ["class.mfct","over.match.funcs"]
mode = "diagnose"
code = "E.overload.none"
*/
struct S {
  int f() const { return 0; }
};
int main() {
  volatile S a;
  return a.f(); // cf-fail
}
