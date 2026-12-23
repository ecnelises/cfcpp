/* cf-test
purpose = "Static and const members cannot share their ordinary parameter list"
clauses = ["class.mfct","class.static.mfct"]
mode = "diagnose"
code = "E.object.conflict"
*/
struct S {
  int f() const;
  static int f(); // cf-fail
};
