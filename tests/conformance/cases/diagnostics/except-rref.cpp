/* cf-test
purpose = "A handler cannot declare an rvalue reference to the exception object."
clauses = ["except.handle"]
mode = "diagnose"
code = "E.catch.type"
*/
void f() {
    try {} catch (int&&) {} // cf-fail
}
