/* cf-test
purpose = "A function declaration cannot specify an alignment."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.target"
*/
alignas(8) void f(); // cf-fail
