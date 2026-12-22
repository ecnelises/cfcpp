/* cf-test
purpose = "No candidate function is viable for an incompatible pointer argument."
clauses = ["over.match.best"]
mode = "diagnose"
code = "E.overload.none"
*/
int convert(int value);
int f() { return convert("abc"); } // cf-fail
