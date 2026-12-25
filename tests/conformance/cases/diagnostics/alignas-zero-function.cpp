/* cf-test
purpose = "An alignment of zero still appertains to the declared function."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.target"
*/
alignas(0) int f(); // cf-fail
