/* cf-test
purpose = "Two definitions of the same block-scope object are ill-formed."
clauses = ["basic.def.odr"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
void f() {
    int i;
    int i; // cf-fail
}
