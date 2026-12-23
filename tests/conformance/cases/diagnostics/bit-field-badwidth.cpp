/* cf-test
purpose = "A bit-field cannot have negative width."
clauses = ["class.bit"]
mode = "diagnose"
code = "E.bitfield.width"
*/
struct S {
  int n : -1; // cf-fail
};
