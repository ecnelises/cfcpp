/* cf-test
purpose = "Copy-initialization cannot use the special bool direct-initialization rule."
clauses = ["dcl.init", "conv.bool"]
mode = "diagnose"
code = "E.type.conversion"
*/
bool b = nullptr; // cf-fail
