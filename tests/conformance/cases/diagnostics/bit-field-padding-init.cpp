/* cf-test
purpose = "An unnamed bit-field cannot have an initializer."
clauses = ["class.bit"]
mode = "diagnose"
code = "E.bitfield.unnamed"
*/
struct S {
  unsigned : 2 = 3; // cf-fail
};
