/* cf-test
purpose = "A null character literal does not form a null pointer constant"
clauses = ["conv.ptr","lex.ccon"]
mode = "diagnose"
code = "E.type.conversion"
*/
int* p = '\0'; // cf-fail
