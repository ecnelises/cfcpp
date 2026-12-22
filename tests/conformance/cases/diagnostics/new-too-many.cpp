/* cf-test
purpose = "A constant array bound must accommodate its initializer list."
clauses = ["expr.new"]
mode = "diagnose"
code = "E.new.bound"
*/
int* f() {
    return new int[1]{10,20}; // cf-fail
}
