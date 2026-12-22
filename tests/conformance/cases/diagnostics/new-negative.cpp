/* cf-test
purpose = "A negative constant array bound makes the new-expression ill-formed."
clauses = ["expr.new"]
mode = "diagnose"
code = "E.new.bound"
*/
int* f() {
    return new int[-1]; // cf-fail
}
