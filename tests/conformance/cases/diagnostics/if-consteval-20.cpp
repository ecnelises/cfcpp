/* cf-test
purpose = "The C++20 if grammar does not permit an if consteval statement."
clauses = ["stmt.if"]
mode = "diagnose"
code = "E.version"
years = [20]
*/
int f() {
    if consteval { return 1; } // cf-fail
    return 2;
}
