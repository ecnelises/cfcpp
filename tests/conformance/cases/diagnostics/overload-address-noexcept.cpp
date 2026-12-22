/* cf-test
purpose = "Function pointer conversions cannot add noexcept to a throwing function"
clauses = ["over.over"]
mode = "diagnose"
code = "E.overload.address"
*/
int f(int n) { return n; }
int f(bool) { return 0; }
int (*p)(int) noexcept = &f; // cf-fail
