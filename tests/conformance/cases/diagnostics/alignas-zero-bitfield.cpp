/* cf-test
purpose = "Even a zero alignment cannot be applied to a bit-field."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.bitfield.specifier"
*/
struct S { alignas(0) unsigned value : 2; }; // cf-fail
