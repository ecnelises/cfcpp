/* cf-test
purpose = "The false boolean literal is not an integer literal for null conversion"
clauses = ["conv.ptr","conv.bool"]
mode = "diagnose"
code = "E.type.conversion"
*/
int* p = false; // cf-fail
