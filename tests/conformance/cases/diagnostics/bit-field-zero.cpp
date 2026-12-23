/* cf-test
purpose = "Only an unnamed field can have zero width."
clauses = ["class.bit"]
mode = "diagnose"
code = "E.bitfield.width"
*/
struct S {
  int n : 0; // cf-fail
};
