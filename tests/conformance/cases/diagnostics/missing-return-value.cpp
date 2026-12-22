/* cf-test
purpose = "A non-void function cannot use a return statement without an operand."
clauses = ["stmt.return"]
mode = "diagnose"
code = "E.return"
*/
int f() {
    return; // cf-fail
}
