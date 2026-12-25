/* cf-test
purpose = "Reject a function type as an alignment operand."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.operand"
*/
alignas(void()) char x; // cf-fail
