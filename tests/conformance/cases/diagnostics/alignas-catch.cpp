/* cf-test
purpose = "An exception declaration cannot impose alignment on its parameter."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.target"
*/
void f() { try {} catch (alignas(8) int i) {} } // cf-fail
