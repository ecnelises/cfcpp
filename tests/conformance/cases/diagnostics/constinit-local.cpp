/* cf-test
purpose = "A constinit specifier cannot be applied to an automatic object."
clauses = ["dcl.constinit"]
mode = "diagnose"
code = "E.init.constinit"
*/
void f() {
    constinit int v = 0; // cf-fail
}
