/* cf-test
purpose = "An overload chosen by its type can denote a deleted function"
clauses = ["over.over"]
mode = "diagnose"
code = "E.overload.deleted"
*/
int f(int n) = delete;
int f(bool) { return 0; }
int (*p)(int) = f; // cf-fail
