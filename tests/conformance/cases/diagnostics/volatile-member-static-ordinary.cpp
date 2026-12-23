/* cf-test
purpose = "Static and non-static members cannot declare the same function"
clauses = ["class.mfct","class.static.mfct"]
mode = "diagnose"
code = "E.object.conflict"
*/
struct S {
  int f();
  static int f(); // cf-fail
};
