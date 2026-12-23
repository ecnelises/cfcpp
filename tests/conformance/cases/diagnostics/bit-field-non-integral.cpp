/* cf-test
purpose = "The bit-field width must be an integral constant expression."
clauses = ["class.bit"]
mode = "diagnose"
code = "E.bitfield.width"
*/
struct S {
  int x : 4.2; // cf-fail
};
