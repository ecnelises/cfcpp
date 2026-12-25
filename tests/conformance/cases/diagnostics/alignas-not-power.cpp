/* cf-test
purpose = "A nonzero alignment must be a supported power of two."
clauses = ["dcl.align", "basic.align"]
mode = "diagnose"
code = "E.sema"
*/
alignas(3) char c; // cf-fail
