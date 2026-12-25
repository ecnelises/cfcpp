/* cf-test
purpose = "An alignment before a stand-alone class declaration does not appertain to the class."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.target"
*/
alignas(8) struct C {int i;}; // cf-fail
