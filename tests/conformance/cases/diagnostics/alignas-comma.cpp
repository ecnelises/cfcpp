/* cf-test
purpose = "An unparenthesized comma cannot separate two alignments in one specifier."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.parse"
*/
alignas(8,16) char c; // cf-fail
