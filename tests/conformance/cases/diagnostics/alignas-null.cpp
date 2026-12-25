/* cf-test
purpose = "Reject a null pointer literal as an alignment operand."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.operand"
*/
alignas(nullptr) char x; // cf-fail
