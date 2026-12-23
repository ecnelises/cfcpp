/* cf-test
purpose = "Floating-point members cannot be bit-fields."
clauses = ["class.bit"]
mode = "diagnose"
code = "E.bitfield.type"
*/
struct S {
  float x : 4; // cf-fail
};
