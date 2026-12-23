/* cf-test
purpose = "A static data member cannot be a bit-field."
clauses = ["class.bit"]
mode = "diagnose"
code = "E.bitfield.specifier"
*/
struct S {
  static int x : 1; // cf-fail
};
