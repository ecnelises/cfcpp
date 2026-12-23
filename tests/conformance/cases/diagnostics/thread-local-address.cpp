/* cf-test
purpose = "A constexpr pointer cannot store the address of a thread object."
clauses = ["expr.const", "basic.stc.thread"]
mode = "diagnose"
code = "E.constexpr"
*/
thread_local int n;
constexpr int *p = &n; // cf-fail
