/* cf-test
purpose = "A variable cannot reduce the alignment of its declared type."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.sema"
*/
alignas(2) double value; // cf-fail
