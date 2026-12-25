/* cf-test
purpose = "Reject void as an alignment operand."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.operand"
*/
alignas(void) char x; // cf-fail
