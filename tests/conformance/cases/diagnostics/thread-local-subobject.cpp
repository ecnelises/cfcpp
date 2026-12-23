/* cf-test
purpose = "A thread variable cannot retain the address of another in a constant initializer."
clauses = ["dcl.constinit", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
thread_local int a[2];
constinit thread_local int *p = &a[1]; // cf-fail
