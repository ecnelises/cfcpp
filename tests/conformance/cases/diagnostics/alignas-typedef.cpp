/* cf-test
purpose = "A typedef declaration cannot impose an alignment on the defined name."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.target"
*/
alignas(8) typedef int T; // cf-fail
