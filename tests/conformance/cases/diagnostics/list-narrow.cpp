/* cf-test
purpose = "List initialization rejects a narrowing floating-to-integral conversion."
clauses = ["dcl.init.list"]
mode = "diagnose"
code = "E.init.narrowing"
*/
int n{4.0}; // cf-fail
