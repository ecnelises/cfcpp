/* cf-test
purpose = "All non-discarded return statements must deduce the same type."
clauses = ["dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.deduction.return"
*/
auto f(bool b) {
    if (b) return 1;
    return 2L; // cf-fail
}
