/* cf-test
purpose = "Reject an undeduced placeholder in a function typedef."
clauses = ["dcl.typedef"]
mode = "diagnose"
code = "E.template.placeholder"
*/
typedef auto Op(int); // cf-fail
int main() { return 42; }
