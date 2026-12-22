/* cf-test
purpose = "A derived member cannot access a protected field through an arbitrary base object."
clauses = ["class.access","class.protected"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
protected:
  int n = 42;
};
struct D : B {
  int get(B &b) {
    return b.n; // cf-fail
  }
};
