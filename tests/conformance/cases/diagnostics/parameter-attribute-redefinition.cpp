/* cf-test
purpose = "Detect a redefinition despite a different parameter attribute."
clauses = ["temp.deduct.call", "temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
template <class T> int f(T n [[maybe_unused]]) { return 42; }
template <class U> int f(U x) { return x; } // cf-fail
