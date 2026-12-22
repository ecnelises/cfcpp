/* cf-test
purpose = "A catch-all handler must be last in its handler sequence."
clauses = ["except.handle"]
mode = "diagnose"
code = "E.catch.order"
*/
void f() {
    try {} catch (...) {} // cf-fail
    catch (int) {}
}
