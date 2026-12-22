/* cf-test
purpose = "The parameter types must match without converting individual arguments"
clauses = ["over.over"]
mode = "diagnose"
code = "E.overload.address"
*/
int f(int n) { return n; }
int f(bool) { return 0; }
int (*p)(long) = f; // cf-fail
