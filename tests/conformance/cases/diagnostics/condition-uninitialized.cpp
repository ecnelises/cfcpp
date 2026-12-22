/* cf-test
purpose = "A variable introduced by a condition requires a brace-or-equal initializer."
clauses = ["stmt.pre"]
mode = "diagnose"
code = "E.condition.initializer"
*/
void f() {
    if (int n) {} // cf-fail
}
