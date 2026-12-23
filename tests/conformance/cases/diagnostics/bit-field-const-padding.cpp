/* cf-test
purpose = "An unnamed bit-field cannot have a const-qualified type."
clauses = ["class.bit"]
mode = "diagnose"
code = "E.bitfield.unnamed"
*/
struct S {
  const int : 2; // cf-fail
};
