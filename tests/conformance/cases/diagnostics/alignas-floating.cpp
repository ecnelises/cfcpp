/* cf-test
purpose = "Reject a floating constant with zero representation as an alignment operand."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.operand"
*/
alignas(0.0) char x; // cf-fail
